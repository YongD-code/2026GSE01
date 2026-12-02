// Included inside Prototype. Disk state is separate from rendering and input state.
bool CanSaveProgress() const
{
    if (titleScreen || openingPlaying || storyScene != StoryScene::None || cemeteryEngaged ||
        storyArena || garEngaged || CityBattle() || operationDefenseActive || levelOne.replayBoss || levelOne.Dead() || chapter.quests.empty() ||
        levelOne.dodgeTime > 0 || levelOne.invulnerability > 0 ||
        levelOne.orderSeal.remaining > 0 || !skillEffects.empty())
    {
        return false;
    }
    for (const auto& shot : levelOne.projectiles)
        if (!shot.residentBattle || Distance(player, shot.position) < 700)
            return false;
    const auto* quest = chapter.Current();
    const bool shrineFight = quest && quest->id == "C203";
    for (const auto& enemy : levelOne.enemies)
    {
        if (shrineFight && StoryEncounter::ShrineEncounter(enemy.boss) && enemy.health > 0)
        {
            return false;
        }
        if (enemy.health > 0 && (enemy.alerted || enemy.returning || enemy.phase != 0) &&
            !enemy.weakened && (enemy.boss != 0 || Distance(player, enemy.position) < 700))
        {
            return false;
        }
    }
    return true;
}

void ProgressNotice(const std::string& text)
{
    saveStatus = text;
    saveStatusTime = 6;
}

bool StartAutomaticSave(SaveGame::State snapshot, int slot)
{
    try
    {
        automaticSaveJob = std::async(std::launch::async,
                                      [snapshot = std::move(snapshot), slot]() mutable
                                      {
                                          const Chapter authored = snapshot.chapter;
                                          return SaveGame::Write(std::move(snapshot), authored, slot);
                                      });
        return true;
    }
    catch (...)
    {
        automaticSaveAllowed = false;
        ProgressNotice("자동 저장을 시작하지 못했습니다. F5로 재시도하세요.");
        return false;
    }
}

void FinishAutomaticSave(bool wait = false)
{
    while (automaticSaveJob.valid())
    {
        if (!wait && automaticSaveJob.wait_for(std::chrono::seconds(0)) != std::future_status::ready)
            return;
        bool success = false;
        try
        {
            success = automaticSaveJob.get();
        }
        catch (...)
        {
            success = false;
        }
        automaticSaveAllowed = success;
        if (!success)
        {
            queuedAutomaticSave.reset();
            ProgressNotice("저장 실패 · 기존 기록 유지. F5로 재시도하세요.");
            return;
        }
        if (!queuedAutomaticSave)
        {
            ProgressNotice("진행을 자동 저장했습니다.");
            return;
        }
        auto next = std::move(*queuedAutomaticSave);
        queuedAutomaticSave.reset();
        if (!StartAutomaticSave(std::move(next.snapshot), next.slot) || !wait)
            return;
    }
}

bool SaveProgress(bool manual, int slot = 0, bool synchronous = false)
{
    FinishAutomaticSave(manual || synchronous);
    if (slot == 0)
        slot = activeSlot;
    if (slot < 1 || slot > 3)
        return false;
    if (!manual && !automaticSaveAllowed)
    {
        return false;
    }
    if (!CanSaveProgress())
    {
        if (manual)
        {
            ProgressNotice("전투·컷신·귀환·사망 중에는 저장할 수 없습니다.");
        }
        return false;
    }
    FrameProfiler::Scope timing(FrameProfiler::Stage::SaveWrite);
    RefreshBestiary();
    SaveGame::State state;
    state.seed = world.seed;
    state.story = SaveGame::StoryHash(chapter);
    state.player = player;
    state.spirit = spirit;
    state.keeper = keeper;
    state.level = levelOne;
    state.residents = population.people;
    state.society = population.society;
    for (const auto& result : levelOne.residentCombatants)
        if (result.id >= 0 && result.id < int(state.residents.size()))
            state.residents[result.id].health = result.health;
    state.spiritEquipped = controlling;
    for (int set = 0; set < SpiritCatalog::SkillSetCount; ++set)
    {
        for (int slot = 0; slot < 4; ++slot)
        {
            state.skillTimers[set][slot] = skillTimers[set][slot];
        }
    }
    state.chapter = chapter;
    state.companion = selectedCompanion;
    state.facing = static_cast<int>(protagonistAnimation.facing);
    state.controlling = controlling;
    state.dialogue = dialoguePending;
    state.speaker = speaker;
    state.message = message;
    state.messageTime = messageTime;
    Tutorials::DiscoverInventory(tutorials, levelOne);
    state.tutorials = tutorials;
    state.hud = hudVisible;
    state.shake = screenShake;
    state.post = r.postProcess.enabled;
    state.bloom = r.postProcess.bloomEnabled;
    auto& enemies = state.level.enemies;
    enemies.erase(std::remove_if(enemies.begin(),
                                 enemies.end(),
                                 [](const LevelOne::Enemy& enemy)
                                 {
                                     return enemy.health <= 0;
                                 }),
                  enemies.end());
    for (const auto& enemy : enemies)
    {
        if (enemy.boss == 0 && !enemy.weakened)
        {
            state.level.camps[enemy.camp].health[enemy.slot] = enemy.health;
        }
    }
    if (!manual && !synchronous)
    {
        // Keep at most one newer checkpoint while an older write is in flight.
        if (automaticSaveJob.valid())
            queuedAutomaticSave.emplace(QueuedSave{std::move(state), slot});
        else if (!StartAutomaticSave(std::move(state), slot))
            return false;
        tutorialsSeenBySlot[slot - 1] = tutorials.shown;
        autoSaveTime = 0;
        return true;
    }
    if (!SaveGame::Write(std::move(state), chapter, slot))
    {
        automaticSaveAllowed = false;
        ProgressNotice("저장 실패 · 기존 기록 유지. 경로·용량을 확인한 뒤 F5로 재시도하세요.");
        return false;
    }
    automaticSaveAllowed = true;
    activeSlot = slot;
    tutorialsSeenBySlot[slot - 1] = tutorials.shown;
    autoSaveTime = 0;
    ProgressNotice(manual ? "진행을 저장했습니다." : "진행을 자동 저장했습니다.");
    return true;
}

void RefreshSavedStoryDialogue()
{
    if (chapter.choicePending)
    {
        if (!ShrineChoiceOpen() && !GarChoiceOpen() && !CityChoiceOpen() && !LabChoiceOpen() &&
            !OperationChoiceOpen() && !FinalChoiceOpen())
        {
            Say("마을 아이", "아이에게 동생의 행방을 물어볼까요?");
        }
        return;
    }
    if (!dialoguePending)
        return;
    const auto* current = chapter.Current();
    if (current &&
        (speaker == current->title || (current->id == "P005" && speaker == "마지막 일격 대신") ||
         (current->id == "P006" && speaker == "붙잡는 손")))
    {
        speaker = current->title;
        message = current->Briefing();
        return;
    }
    if (chapter.step <= 0 || chapter.step > int(chapter.quests.size()))
        return;
    const auto& previous = chapter.quests[chapter.step - 1];
    for (const auto& site : StoryLayout::Sites())
    {
        if (speaker == site.name &&
            (previous.trigger == "talk:" + site.id || previous.trigger == "inspect:" + site.id ||
             previous.trigger == "choice:" + site.id))
        {
            message = previous.dialogue;
            return;
        }
    }
}

void UpgradeArenaSave(SaveGame::State& state)
{
    if (state.formatVersion >= 14)
        return;
    auto& level = state.level;
    // Older road battles cannot be resumed at their old coordinates.
    level.enemies.erase(std::remove_if(level.enemies.begin(),
                                       level.enemies.end(),
                                       [](const LevelOne::Enemy& enemy)
                                       {
                                           return StoryRoom::ForEncounter(enemy.boss) &&
                                                  !enemy.weakened;
                                       }),
                        level.enemies.end());
    for (auto& enemy : level.enemies)
    {
        if (enemy.weakened)
        {
            if (const auto* room = StoryRoom::ForEncounter(enemy.boss))
            {
                enemy.position = enemy.home = StoryRoom::Boss(*room);
                enemy.trail.assign(1, enemy.home);
                enemy.remnantTime = -1.f;
            }
        }
    }
    level.eaterSealReady = state.chapter.step > chapter.Index("P007_SEAL");
    if (state.chapter.step > chapter.Index("P007"))
        level.resolvedBosses.insert(StoryEncounter::EaterBoss);
    if (state.chapter.step > chapter.Index("C108"))
        level.resolvedBosses.insert(StoryEncounter::SaintBoss);
    for (int id : {StoryEncounter::EaterBoss, StoryEncounter::SaintBoss})
    {
        if (!level.resolvedBosses.count(id))
            continue;
        const auto& definition = StoryEncounter::Get(id);
        auto* remnant = level.ActiveStoryEnemy(id);
        const bool owned = std::any_of(level.collection.begin(),
                                       level.collection.end(),
                                       [&definition](const LevelOne::SpiritInstance& member)
                                       {
                                           return member.species == definition.species;
                                       });
        if (!remnant && (owned || (id == StoryEncounter::SaintBoss && level.saintRemains > 0)))
        {
            level.finishedAdvancedRemnants |= StoryEncounter::AdvancedCaptureBit(id);
            continue;
        }
        const WorldPoint at = id == StoryEncounter::EaterBoss
                                  ? (level.eaterSealReady ? WorldPoint{CemeteryRoom::Seal().x - 95,
                                                                       CemeteryRoom::Seal().y + 75}
                                                          : CemeteryRoom::Boss())
                                  : StoryRoom::Boss(*StoryRoom::ForEncounter(id));
        if (!remnant)
        {
            remnant = level.EnsureAdvancedRemnant(id, at);
        }
        if (!remnant)
            continue;
        remnant->position = remnant->home = at;
        remnant->trail.assign(1, at);
        remnant->weakened = true;
        remnant->remnantRarity = 4;
        remnant->remnantTime = -1.f;
        remnant->alerted = remnant->returning = false;
        if (id == StoryEncounter::EaterBoss && level.eaterSealReady)
            ++level.tickets[2];
    }
}

bool LoadProgress(bool startup = false, int slot = 0)
{
    FinishAutomaticSave(true);
    if (slot == 0)
        slot = activeSlot;
    if (!startup && !levelOne.Dead() && !CanSaveProgress())
    {
        ProgressNotice("전투가 끝난 뒤 불러오세요. 사망 후에도 F9로 돌아갈 수 있습니다.");
        return false;
    }
    SaveGame::State state;
    const auto result = SaveGame::Load(chapter, state, slot);
    if (result == SaveGame::Result::Missing)
    {
        ProgressNotice("이 슬롯에는 저장된 진행이 없습니다.");
        return false;
    }
    if (result == SaveGame::Result::Invalid)
    {
        automaticSaveAllowed = false;
        ProgressNotice("퀘스트 구성이 다르거나 손상된 기록입니다. 기존 슬롯을 보존하고 빈 슬롯에서 "
                       "새 여정을 시작하세요.");
        return false;
    }
    // Validate collision using a temporary world before modifying the live session.
    World restoredWorld;
    restoredWorld.seed = state.seed;
    auto blocked = [&](WorldPoint p)
    {
        if (StoryRoom::Barrier(p) || restoredWorld.Blocked(p))
        {
            return true;
        }
        for (const auto& object : villageObjects)
        {
            if (p.x > object.x - 12 && p.x < object.x + object.w + 12 && p.y > object.y - 12 &&
                p.y < object.y + object.d + 12)
            {
                return true;
            }
        }
        return false;
    };
    if (state.formatVersion < 17)
    {
        const auto repairCity = [&](WorldPoint p)
        {
            if (const auto* room = StoryRoom::At(p))
                if (room->encounter == StoryEncounter::MirrorFaces)
                {
                    const auto bounds = StoryRoom::Bounds(*room);
                    return Population::OpenPoint({bounds.x + bounds.w * .5, bounds.y + bounds.d + 48}, blocked);
                }
            return World::CityReserved(p, 16) && blocked(p) ? Population::OpenPoint(p, blocked) : p;
        };
        state.player = repairCity(state.player);
        state.spirit = repairCity(state.spirit);
    }
    if (state.formatVersion < 18)
    {
        const auto repairLab = [&](WorldPoint p)
        {
            if (const auto* room = StoryRoom::At(p))
                if (room->encounter == StoryEncounter::FailedHeir || room->encounter == StoryEncounter::MemoryKing)
                {
                    const auto bounds = StoryRoom::Bounds(*room);
                    return Population::OpenPoint({bounds.x + bounds.w * .5, bounds.y + bounds.d + 48}, blocked);
                }
            return World::LabReserved(p, 16) && blocked(p) ? Population::OpenPoint(p, blocked) : p;
        };
        state.player = repairLab(state.player);
        state.spirit = repairLab(state.spirit);
    }
    if (state.formatVersion < 19)
    {
        const auto repairOperation = [&](WorldPoint p)
        {
            if (const auto* room = StoryRoom::At(p))
                if (room->encounter == StoryEncounter::WarRelay || room->encounter == StoryEncounter::RemoteAvatar)
                {
                    const auto bounds = StoryRoom::Bounds(*room);
                    return Population::OpenPoint({bounds.x + bounds.w * .5, bounds.y + bounds.d + 48}, blocked);
                }
            return World::OperationReserved(p, 16) && blocked(p) ? Population::OpenPoint(p, blocked) : p;
        };
        state.player = repairOperation(state.player);
        state.spirit = repairOperation(state.spirit);
    }
    if (state.formatVersion < 20)
    {
        const auto repairFinal = [&](WorldPoint p)
        {
            if (const auto* room = StoryRoom::At(p))
                if (room->encounter == StoryEncounter::Mazak || room->encounter == StoryEncounter::NameEater)
                {
                    const auto bounds = StoryRoom::Bounds(*room);
                    return Population::OpenPoint({bounds.x + bounds.w * .5, bounds.y + bounds.d + 48}, blocked);
                }
            return World::FinalReserved(p, 16) && blocked(p) ? Population::OpenPoint(p, blocked) : p;
        };
        state.player = repairFinal(state.player);
        state.spirit = repairFinal(state.spirit);
    }
    if (state.formatVersion < 7)
    {
        state.player = Population::OpenPoint(state.player, blocked);
        state.spirit = Population::OpenPoint(state.spirit, blocked);
        for (auto& enemy : state.level.enemies)
        {
            if (enemy.weakened && blocked(enemy.position))
            {
                enemy.position = Population::OpenPoint(enemy.position, blocked);
            }
        }
        // Previous outdoor camps can now lie in a residential block. Keep story encounters
        // and capturable remnants; ordinary dormant camps are streamed again outside villages.
        state.level.enemies.erase(std::remove_if(state.level.enemies.begin(),
                                                 state.level.enemies.end(),
                                                 [](const LevelOne::Enemy& enemy)
                                                 {
                                                     return enemy.boss == 0 && !enemy.weakened &&
                                                            World::Settlement(enemy.position.x,
                                                                              enemy.position.y);
                                                 }),
                                  state.level.enemies.end());
    }
    if (state.formatVersion < 12)
    {
        // The only added solid footprint is the shrine hall. Preserve old slots
        // whose player or dormant actor happened to stand where it was built.
        const auto inNewHall = [](WorldPoint p)
        {
            return p.x > 1368 && p.x < 1532 && p.y > 338 && p.y < 404;
        };
        if (inNewHall(state.player))
        {
            state.player = Population::OpenPoint(state.player, blocked);
        }
        if (inNewHall(state.spirit))
        {
            state.spirit = Population::OpenPoint(state.spirit, blocked);
        }
        for (auto& enemy : state.level.enemies)
        {
            if (inNewHall(enemy.position) || inNewHall(enemy.home))
            {
                enemy.position = Population::OpenPoint(enemy.position, blocked);
                enemy.home = enemy.position;
                enemy.trail.assign(1, enemy.home);
            }
        }
    }
    if (state.formatVersion < 13)
    {
        // Three new solid footprints: the record post and the two city gate halls.
        const auto inNewStoryBuilding = [](WorldPoint p)
        {
            return (p.x > 2348 && p.x < 2552 && p.y > 288 && p.y < 422) ||
                   (p.x > 2098 && p.x < 2277 && p.y > -802 && p.y < -673) ||
                   (p.x > 2418 && p.x < 2597 && p.y > -802 && p.y < -673);
        };
        if (inNewStoryBuilding(state.player))
            state.player = Population::OpenPoint(state.player, blocked);
        if (inNewStoryBuilding(state.spirit))
            state.spirit = Population::OpenPoint(state.spirit, blocked);
        for (auto& enemy : state.level.enemies)
        {
            if (inNewStoryBuilding(enemy.position) || inNewStoryBuilding(enemy.home))
            {
                enemy.position = Population::OpenPoint(enemy.position, blocked);
                enemy.home = enemy.position;
                enemy.trail.assign(1, enemy.home);
            }
        }
    }
    if (state.formatVersion < 14)
    {
        const auto outsideWall = [&](WorldPoint p)
        {
            return StoryRoom::Barrier(p) || blocked(p);
        };
        if (StoryRoom::Barrier(state.player))
            state.player = Population::OpenPoint(state.player, outsideWall);
        if (StoryRoom::Barrier(state.spirit))
            state.spirit = Population::OpenPoint(state.spirit, outsideWall);
        UpgradeArenaSave(state);
    }
    // Legacy saves did not retain failure counts. The existing saint reward is
    // evidence of at least one failure; never infer failures for the other boss.
    if (state.formatVersion < 15 && state.level.saintRemains > 0 &&
        state.level.CanReplayBoss(StoryEncounter::SaintBoss))
        state.level.advancedCaptureFailures[1] = 1;
    const bool recallSavedCompanion =
        !state.controlling && !state.level.collection.empty() &&
        Distance(state.player, state.spirit) > CompanionRecallDistance;
    if (recallSavedCompanion)
    {
        // Restore a distant follower near the body before checking its saved position.
        state.spirit = state.player;
    }
    if (blocked(state.player) || (!state.level.collection.empty() && blocked(state.spirit)))
    {
        automaticSaveAllowed = false;
        ProgressNotice("저장 위치가 현재 지형과 충돌합니다. 기존 기록을 보존합니다.");
        return false;
    }
    state.chapter.quests = chapter.quests;
    state.level.captureRules.Load();
    state.level.LoadCombat();
    state.level.SanitizeFieldEncounters();
    world = std::move(restoredWorld);
    levelOne = std::move(state.level);
    ResetBestiary();
    population.people = std::move(state.residents);
    population.society = std::move(state.society);
    population.seed = world.seed;
    population.planningCursor = 0;
    population.RepairPlacement(
        [this](WorldPoint p)
        {
            return CemeteryRoom::Contains(p, 15) || World::BossRoomReserved(p, 15) || Blocked(p);
        });
    chapter = std::move(state.chapter);
    tutorials = state.tutorials;
    tutorials.Remember(tutorialsSeenBySlot[slot - 1]);
    ResetTutorialDisplay();
    storyTrialTime = 0;
    player = state.player;
    spirit = state.spirit;
    keeper = state.keeper;
    selectedCompanion = state.companion;
    captured = !levelOne.collection.empty();
    capturedSpirit = captured ? levelOne.collection[selectedCompanion].species : 0;
    controlling = state.controlling;
    dialoguePending = state.dialogue;
    speaker = std::move(state.speaker);
    message = std::move(state.message);
    messageTime = state.messageTime;
    hudVisible = state.hud;
    screenShake = state.shake;
    r.postProcess.enabled = state.post;
    r.postProcess.bloomEnabled = state.bloom;
    journal = false;
    pauseMenu = false;
    exitConfirm = false;
    exitRequested = false;
    skipExitSave = false;
    collectionPage = 0;
    eventPage = 0;
    protagonistAnimation = SpriteAnimation();
    ResetControls(true);
    dialoguePage = 0;
    RefreshSavedStoryDialogue();
    RestoreResidentDialogue();
    for (int set = 0; set < SpiritCatalog::SkillSetCount; ++set)
    {
        for (int slotIndex = 0; slotIndex < 4; ++slotIndex)
        {
            skillTimers[set][slotIndex] = state.skillTimers[set][slotIndex];
        }
    }
    movementVelocity = {0, 0};
    movementWasControlling = false;
    protagonistStopTime = .08f;
    protagonistAnimation.facing = static_cast<Facing>(state.facing);
    ResetCharacterPresentation();
    companionAnimation = SpriteAnimation();
    moving = false;
    protagonistSprinting = false;
    dodgeHeld = false;
    ClearInput();
    RestoreStoryEvent();
    if (recallSavedCompanion)
    {
        RecallCompanion(true, false);
    }
    camera = controlling ? spirit : player;
    world.Stream(camera, camera, width, height);
    autoSaveTime = 0;
    automaticSaveAllowed = true;
    activeSlot = slot;
    titleScreen = false;
    openingPlaying = openingSkipping = false;
    openingPending = false;
    openingTime = openingExitTime = 0;
    openingFade = .7f;
    ProgressNotice(result == SaveGame::Result::Backup ? "이전 백업에서 진행을 복구했습니다."
                                                      : "저장된 여정을 이어갑니다.");
    return true;
}
