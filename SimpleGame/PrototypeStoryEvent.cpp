#include "stdafx.h"
#include "Prototype.h"

bool Prototype::CemeteryCleared() const
{
    return levelOne.replayBoss != StoryEncounter::EaterBoss &&
           (levelOne.resolvedBosses.count(1) != 0 || chapter.step > chapter.Index("P007"));
}

bool Prototype::StoryVisible(const StoryLayout::Site& site) const
{
    if (site.id == "sibling" && (levelOne.finale.family || storyScene == StoryScene::FinalHomecoming))
        return true;
    if (storyScene == StoryScene::FinalInjury)
    {
        if (site.id == "raen_rescued") return true;
        if (site.id == "raen_final") return false;
    }
    if ((site.id == "raen_return" && chapter.step >= chapter.Index("C602")) ||
        ((site.id == "op_transport" || site.id == "op_ward" || site.id == "op_aid") &&
         chapter.step >= chapter.Index("C602")) ||
        (site.id == "final_ward_plan" && chapter.step >= chapter.Index("C605_RESCUE")) ||
        ((site.id == "final_sibling" || site.id == "raen_rescued") &&
         (levelOne.finale.family || storyScene == StoryScene::FinalHomecoming)) ||
        (site.id.compare(0, 11, "final_name_") == 0 && storyArena != StoryEncounter::NameEater) ||
        (site.id.compare(0, 11, "final_seal_") == 0 && storyArena != StoryEncounter::FinalCurse) ||
        (site.id == "final_core" && (!levelOne.finale.coreExposed || storyArena != StoryEncounter::FinalCurse)))
        return false;
    if ((site.id == "op_support_person" && (levelOne.operation.support & 1)) ||
        (site.id == "op_gar" && levelOne.garChoice != 1) ||
        (site.id == "op_baker" && levelOne.city.meal != 2) ||
        (site.id == "op_survivor" && levelOne.lab.rescue != 5) ||
        ((site.id == "op_central_return" || site.id == "op_sibling_mark") &&
         !levelOne.operation.opened && storyScene != StoryScene::OperationDeparture))
        return false;
    if ((site.id == "lab_victim" && levelOne.lab.rescue >= 4) ||
        (site.id == "lab_survivor" && levelOne.lab.rescue < 4) ||
        (site.id == "lab_successor" && !levelOne.lab.successor) ||
        (site.id == "lab_core" && storyArena != StoryEncounter::MemoryKing) ||
        ((site.id == "lab_power_a" || site.id == "lab_power_b" || site.id == "lab_evacuation") &&
         storyArena != StoryEncounter::MemoryKing))
        return false;
    if ((site.id == "city_grain" && (levelOne.city.supplies & 1)) ||
        (site.id == "city_oven" && (levelOne.city.supplies & 2)) ||
        (site.id == "city_insignia" && levelOne.city.knightRelic) ||
        (site.id == "city_knight" && levelOne.city.knightChoice != 0))
        return false;
    if (site.id == "gar_post" && storyScene == StoryScene::GarVictory)
        return true;
    if ((site.id == "gar_index" && levelOne.garChoice == 2) ||
        (site.id == "gar_external" && levelOne.garChoice != 2) ||
        (site.id == "gar_after" && levelOne.garChoice == 2))
    {
        return false;
    }
    return StoryLayout::Visible(site, chapter) && (site.id != "seal" || CemeteryCleared());
}

WorldPoint Prototype::StoryPosition(const StoryLayout::Site& site) const
{
    if (site.id == "sibling" && (levelOne.finale.family || storyScene == StoryScene::FinalHomecoming))
        return StoryLayout::FinalHomeSibling;
    if (site.id == "lab_successor" && chapter.step >= chapter.Index("E003"))
        return StoryLayout::FinalHomeSuccessor;
    if (site.id == "final_sibling" && chapter.step >= chapter.Index("C605_RESCUE"))
        return levelOne.finale.sibling;
    if (site.id == "raen_rescued")
        return storyScene == StoryScene::FinalInjury ? StoryLayout::FinalWounded : levelOne.finale.raen;
    if (site.id == "lab_survivor" && levelOne.lab.rescue == 4)
        return levelOne.lab.escort;
    return site.id == "seal" ? CemeteryRoom::Seal() : site.position;
}

WorldPoint Prototype::StoryObjectivePosition(const Chapter::Quest& quest) const
{
    if (FinalNeedsEntrance(quest) || (storyArena == StoryEncounter::NameEater && quest.id == "C604") ||
        (storyArena == StoryEncounter::FinalCurse && (quest.id == "C607" || quest.id == "C608")))
        return FinalObjectivePosition(quest);
    if (OperationNeedsEntrance(quest)) return OperationObjectivePosition(quest);
    if (LabNeedsEntrance(quest) || (storyArena == StoryEncounter::MemoryKing &&
        (quest.id == "C404" || quest.id == "C405")))
        return LabObjectivePosition(quest);
    if (const auto* inside = StoryRoom::At(player))
    {
        if (quest.id != inside->quest || !storyArena)
            return StoryRoom::Entry(*inside);
    }
    if (const auto* room = StoryRoom::ForQuest(quest.id))
    {
        if (storyArena == room->encounter)
        {
            for (const auto& enemy : levelOne.enemies)
                if (enemy.boss == room->encounter && enemy.health > 0 && !enemy.weakened)
                    return enemy.position;
            return StoryRoom::Boss(*room);
        }
        return room->outside;
    }
    if (IsCityTask(quest))
        return CityObjectivePosition(quest);
    if (IsLabTask(quest))
        return LabObjectivePosition(quest);
    if (IsOperationTask(quest))
        return OperationObjectivePosition(quest);
    if (IsFinalTask(quest))
        return FinalObjectivePosition(quest);
    if (quest.id == "C205")
    {
        if (garEngaged)
        {
            for (const auto& enemy : levelOne.enemies)
                if (enemy.boss == StoryEncounter::Gar && enemy.health > 0)
                    return enemy.position;
            return GarCourt::Boss;
        }
        return GarCourt::Gate;
    }
    if (quest.id == "C207")
    {
        return GarRecordPosition();
    }
    if (quest.id == "C203")
    {
        if (!(levelOne.shrineFrames & 1))
        {
            return StoryLayout::ShrineFrameA;
        }
        if (!(levelOne.shrineFrames & 2))
        {
            return StoryLayout::ShrineFrameB;
        }
        for (const auto& enemy : levelOne.enemies)
        {
            if (enemy.boss == StoryEncounter::ShrineGuard && enemy.health > 0)
            {
                return enemy.position;
            }
        }
    }
    if (quest.id == "C203" || quest.id == "C203_RESULT")
    {
        for (const auto& enemy : levelOne.enemies)
        {
            if (enemy.boss == StoryEncounter::BellWraith && enemy.health > 0)
            {
                return enemy.position;
            }
        }
    }
    if (quest.id == "P007")
    {
        return cemeteryEngaged ? CemeteryRoom::Boss() : CemeteryRoom::Gate();
    }
    if (quest.id == "P007_SEAL")
    {
        return CemeteryRoom::Seal();
    }
    if (quest.id == "C201")
    {
        const LevelOne::Enemy* closest = nullptr;
        const WorldPoint focus = controlling ? spirit : player;
        for (const auto& enemy : levelOne.enemies)
        {
            if (enemy.health > 0 && StoryEncounter::Get(enemy.boss).humanAttack >= 0 &&
                (!closest || Distance(focus, enemy.position) < Distance(focus, closest->position)))
            {
                closest = &enemy;
            }
        }
        return closest ? closest->position : quest.destination;
    }
    return quest.trigger == "skill" ? player : quest.destination;
}

std::string Prototype::StoryObjectiveText(const Chapter::Quest& quest) const
{
    if (FinalNeedsEntrance(quest) || (storyArena == StoryEncounter::NameEater && quest.id == "C604") ||
        (storyArena == StoryEncounter::FinalCurse && (quest.id == "C607" || quest.id == "C608")))
        return FinalObjectiveText(quest);
    if (OperationNeedsEntrance(quest)) return OperationObjectiveText(quest);
    if (LabNeedsEntrance(quest) || (storyArena == StoryEncounter::MemoryKing &&
        (quest.id == "C404" || quest.id == "C405")))
        return LabObjectiveText(quest);
    if (const auto* inside = StoryRoom::At(player))
    {
        if (quest.id != inside->quest || !storyArena)
            return StoryEncounter::Get(inside->encounter).capturable
                       ? "입구의 귀환문에서 F · 잔영 포획은 선택"
                       : "입구의 귀환문에서 F로 다음 장소 이동";
    }
    if (const auto* room = StoryRoom::ForQuest(quest.id))
    {
        if (storyArena != room->encounter)
            return std::string(room->name) + " 입구에서 F";
        if (room->encounter != StoryEncounter::SaintBoss || !chapter.saintSealUnderstood)
            return std::string(StoryEncounter::Get(room->encounter).name) + " 격파";
    }
    if (IsCityTask(quest))
        return CityObjectiveText(quest);
    if (IsLabTask(quest))
        return LabObjectiveText(quest);
    if (IsOperationTask(quest))
        return OperationObjectiveText(quest);
    if (IsFinalTask(quest))
        return FinalObjectiveText(quest);
    if (quest.id == "C205")
        return garEngaged ? "가르 체력을 10%까지 낮추기" : "결투장 입구에서 F로 진입하기";
    if (quest.id == "C207")
    {
        if (!(levelOne.garRecords & 1))
            return levelOne.garChoice == 2 ? "외부 인계실 사본에서 운송 번호 찾기"
                                           : "전초 기록소 인계 색인에서 운송 번호 찾기";
        if (!(levelOne.garRecords & 2))
            return "수도원 장부의 운송 번호와 대조하기";
        return "도시행 운송대장에서 이송자 특징 확인하기";
    }
    if (quest.id == "C203")
    {
        if (!(levelOne.shrineFrames & 1))
        {
            return "서쪽 금빛 봉인틀에서 F로 연결 끊기";
        }
        if (!(levelOne.shrineFrames & 2))
        {
            return "동쪽 금빛 봉인틀에서 F로 연결 끊기";
        }
        if (!levelOne.resolvedBosses.count(StoryEncounter::ShrineGuard))
        {
            return "성흔회 포획기사 제압하기";
        }
        return "종을 듣는 자의 체력을 20% 이하로 낮추기";
    }
    if (quest.id == "C203_RESULT" && controlling)
    {
        return "B로 본체에 돌아와 종 주령 가까이에서 F";
    }
    if (quest.id == "P007")
    {
        return cemeteryEngaged ? "묘역 안의 울음 먹는 자를 격파하기"
                               : "공동묘지 북쪽 봉인문에서 F로 묘역에 진입하기";
    }
    if (quest.id == "P007_SEAL")
    {
        return "묘역 북동쪽 석벽의 봉인 흔적을 조사해 두 파편 확보하기";
    }
    if (quest.id == "C108" && chapter.saintSealUnderstood)
    {
        return "성자 격파 · 기도 중 빛나는 봉인은 F 또는 기억의 결박으로 파훼";
    }
    return quest.objective;
}

int Prototype::DefeatedOrderGuards() const
{
    int defeated = 0;
    for (const auto& guard : StoryLayout::OrderGuards)
    {
        defeated += levelOne.resolvedBosses.count(guard.encounter) != 0;
    }
    return defeated;
}

bool Prototype::UpdateMonasteryEscape(const Chapter::Quest& quest)
{
    if (quest.id == "C200")
    {
        if (chapter.rewardPending)
        {
            return false;
        }
        if (Distance(player, quest.destination) < 85)
        {
            AdvanceChapter();
            autoSaveTime = 30;
        }
        return true;
    }
    if (quest.id == "C201_RAEN" || quest.id == "C201_LEDGER")
    {
        chapter.rewardPending = false;
        return true;
    }
    if (quest.id != "C201")
    {
        return false;
    }
    if (chapter.rewardPending)
    {
        chapter.rewardPending = false;
        Say(quest.title, quest.dialogue);
    }
    if (DefeatedOrderGuards() == int(StoryLayout::OrderGuards.size()))
    {
        AdvanceChapter();
        autoSaveTime = 30;
        return true;
    }
    if (Distance(player, quest.destination) < 380)
    {
        for (const auto& guard : StoryLayout::OrderGuards)
        {
            levelOne.EnsureBoss(guard.encounter,
                                guard.position,
                                player,
                                [this](WorldPoint p)
                                {
                                    return Blocked(p);
                                });
        }
    }
    return true;
}

int Prototype::ShrineProgress() const
{
    int progress = (levelOne.shrineFrames & 1 ? 1 : 0) + (levelOne.shrineFrames & 2 ? 1 : 0);
    progress += levelOne.resolvedBosses.count(StoryEncounter::ShrineGuard) != 0;
    for (const auto& enemy : levelOne.enemies)
    {
        if (enemy.boss == StoryEncounter::BellWraith && enemy.weakened && enemy.health > 0)
        {
            ++progress;
        }
    }
    return progress;
}

bool Prototype::UpdateShrine(const Chapter::Quest& quest)
{
    if (quest.id == "C203_RESULT" || quest.id == "C203_LEDGER")
    {
        chapter.rewardPending = false;
        return true;
    }
    if (quest.id != "C203")
    {
        return false;
    }
    if (chapter.rewardPending)
    {
        chapter.rewardPending = false;
        // A safe snapshot immediately before the authored actors enter combat.
        // If disk saving fails, the existing slot is preserved.
        SaveProgress(false);
    }
    if (Distance(player, StoryLayout::ShrineBell) < 300)
    {
        // Reuse the authored encounter actors. No periodic wave spawning.
        auto blocked = [this](WorldPoint p)
        {
            return Blocked(p);
        };
        levelOne.EnsureBoss(
            StoryEncounter::BellWraith, StoryLayout::ShrineBell, StoryLayout::ShrineGate, blocked);
        levelOne.EnsureBoss(StoryEncounter::ShrineGuard,
                            StoryLayout::ShrineGuard,
                            StoryLayout::ShrineGate,
                            blocked);
        if (!shrineIntroShown && levelOne.ActiveStoryEnemy(StoryEncounter::BellWraith) &&
            levelOne.ActiveStoryEnemy(StoryEncounter::ShrineGuard))
        {
            shrineIntroShown = true;
            StartStoryScene(StoryScene::ShrineEntrance);
            return true;
        }
    }
    levelOne.RefreshShrineWeakness();
    if (ShrineProgress() == 4)
    {
        StartStoryScene(StoryScene::ShrineVictory);
    }
    return true;
}

bool Prototype::ShrineChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && quest->id == "C203_RESULT";
}

bool Prototype::NearShrineSpirit() const
{
    const auto* quest = chapter.Current();
    if (controlling || !quest || quest->id != "C203_RESULT")
    {
        return false;
    }
    for (const auto& enemy : levelOne.enemies)
    {
        if (enemy.boss == StoryEncounter::BellWraith && enemy.weakened && enemy.health > 0 &&
            Distance(player, enemy.position) < 110)
        {
            return true;
        }
    }
    return false;
}

bool Prototype::InteractShrine()
{
    const auto* quest = chapter.Current();
    if (!quest || controlling)
    {
        return false;
    }
    if (quest->id == "C203")
    {
        const WorldPoint frames[] = {StoryLayout::ShrineFrameA, StoryLayout::ShrineFrameB};
        for (int i = 0; i < 2; ++i)
        {
            if (Distance(player, frames[i]) < 62 && !(levelOne.shrineFrames & (1 << i)))
            {
                levelOne.shrineFrames |= 1 << i;
                levelOne.RefreshShrineWeakness();
                Say("포획 봉인틀",
                    levelOne.shrineFrames == 3 ? "두 연결이 끊겼다. 종 주령을 약화할 수 있다."
                                               : "연결 하나가 끊겼다. 다른 봉인틀도 해체하자.");
                return true;
            }
        }
    }
    if (NearShrineSpirit())
    {
        ClearInput();
        levelOne.notice.clear();
        chapter.choicePending = true;
        return true;
    }
    return false;
}

void Prototype::ChooseShrine(int disposition)
{
    if (!ShrineChoiceOpen())
    {
        return;
    }
    if (disposition == 4)
    {
        chapter.choicePending = false;
        levelOne.notice.clear();
        ClearInput();
        return;
    }
    if (!NearShrineSpirit() || !levelOne.DisposeShrineSpirit(disposition))
    {
        return;
    }
    chapter.choicePending = false;
    ClearInput();
    levelOne.notice.clear();
    const char* results[] = {"",
                             "종 주령을 봉인했다. 도감의 목 없는 순례자 개체 기록에서 확인하자.",
                             "종에 묶인 원념을 풀어 주령을 정화했다.",
                             "성흔회 연락병에게 주령의 봉인을 인계했다."};
    Say("잔향의 결말", std::string(results[disposition]) + " 종 받침에 남은 인계표를 조사하자.");
    dialoguePending = true;
    AdvanceChapter();
    autoSaveTime = 30;
}

WorldPoint Prototype::GarRecordPosition() const
{
    if (!(levelOne.garRecords & 1))
        return levelOne.garChoice == 2 ? StoryLayout::GarExternal : StoryLayout::GarIndex;
    if (!(levelOne.garRecords & 2))
        return StoryLayout::GarLedger;
    return StoryLayout::GarCopy;
}

bool Prototype::GarChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && quest->id == "C206";
}

bool Prototype::UpdateGar(const Chapter::Quest& quest)
{
    if (quest.id == "C205")
    {
        chapter.rewardPending = false;
        if (levelOne.resolvedBosses.count(StoryEncounter::Gar))
            FinishGarDuel();
        return true;
    }
    if (quest.id == "C206" || quest.id == "C207" || quest.id == "C208")
    {
        chapter.rewardPending = false;
        return true;
    }
    return false;
}

bool Prototype::InteractGar()
{
    const auto* quest = chapter.Current();
    if (!quest || controlling)
        return false;
    if (quest->id == "C205" && !garEngaged && Distance(player, GarCourt::Gate) < 85)
    {
        EnterGar();
        return true;
    }
    if (quest->id == "C206" && Distance(player, StoryLayout::GarPost) < 90)
    {
        ClearInput();
        chapter.choicePending = true;
        return true;
    }
    if (quest->id == "C207" && Distance(player, GarRecordPosition()) < 62)
    {
        const int before = levelOne.garRecords;
        levelOne.garRecords = before == 0 ? 1 : before == 1 ? 3 : 7;
        ClearInput();
        if (before == 0)
            Say("운송 번호",
                levelOne.garChoice == 2
                    ? "후송 인력이 남긴 외부 인계실의 사본에서 사당의 번호와 같은 항목을 찾았다."
                    : "가르가 알려 준 색인에서 사당의 운송 번호를 찾았다.");
        else if (before == 1)
            Say("수도원 장부",
                "번호는 폐수문 중계 창고의 장부와 일치한다. 이어지는 목적지를 확인하자.");
        else
        {
            Say("도시행 운송대장",
                "최근 이송자 기록에 동생의 신체 특징과 일치하는 항목이 있다. 목적지는 죽은 자의 "
                "도시다. 아직 이름은 확인할 수 없다.");
            AdvanceChapter();
        }
        dialoguePending = true;
        autoSaveTime = 30;
        return true;
    }
    if (quest->id == "C208" && Distance(player, StoryLayout::CityGate) < 75)
    {
        StartStoryScene(StoryScene::CityArrival);
        return true;
    }
    return false;
}

void Prototype::ChooseGar(int choice)
{
    if (!GarChoiceOpen() || choice < 1 || choice > 4)
        return;
    chapter.choicePending = false;
    ClearInput();
    if (choice == 4)
        return;
    levelOne.garChoice = choice;
    if (choice == 2)
    {
        AdvanceChapter();
        StartStoryScene(StoryScene::GarEscort);
        return;
    }
    const char* lines[] = {"",
                           "가르: 네가 살려둘 줄은 몰랐다. 일곱 번째 종이 울리면 죽은 자와 산 자의 "
                           "경계가 무너진다. 전초 기록소를 열어 주겠다.",
                           "",
                           "가르: 일곱 번째 종이 울리면 경계가 무너진다. 네 말을 전부 믿지는 "
                           "않겠지만 기록소에서 증거를 확인해라."};
    Say("결투의 결과", lines[choice]);
    dialoguePending = true;
    AdvanceChapter();
    autoSaveTime = 30;
}

void Prototype::EnterGar()
{
    SaveProgress(false);
    ClearInput();
    controlling = false;
    levelOne.damageSpirit = -1;
    player = GarCourt::Entry;
    spirit = {player.x + 30, player.y - 20};
    // Ordinary roaming combatants are not part of the duel. Return them to their homes.
    for (auto& enemy : levelOne.enemies)
    {
        if (enemy.boss == 0 && !enemy.weakened && GarCourt::Contains(enemy.position, 20))
        {
            enemy.position = enemy.home;
            enemy.alerted = enemy.returning = false;
            enemy.phase = 0;
            enemy.trail.assign(1, enemy.home);
        }
    }
    garEngaged = true;
    levelOne.arenaBoss = StoryEncounter::Gar;
    levelOne.EnsureBoss(StoryEncounter::Gar,
                        GarCourt::Boss,
                        player,
                        [this](WorldPoint p)
                        {
                            return Blocked(p);
                        });
    auto* gar = levelOne.ActiveStoryEnemy(StoryEncounter::Gar);
    if (!gar)
    {
        garEngaged = false;
        levelOne.arenaBoss = 0;
        player = spirit = GarCourt::Outside;
        Say("결투장", "전투 장소를 준비하지 못했습니다. 입구에서 다시 시도하세요.");
        return;
    }
    gar->alerted = true;
    StartStoryScene(StoryScene::GarEntrance);
}

void Prototype::FinishGarDuel()
{
    const auto* quest = chapter.Current();
    if (!quest || quest->id != "C205" || !levelOne.resolvedBosses.count(StoryEncounter::Gar))
        return;
    garEngaged = false;
    levelOne.arenaBoss = 0;
    levelOne.orderSeal = {};
    levelOne.health = (std::max)(1.f, levelOne.health);
    controlling = false;
    levelOne.damageSpirit = -1;
    spirit = player;
    skillEffects.clear();
    levelOne.basicStrikes.clear();
    levelOne.blessing = {};
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [](const LevelOne::Projectile& shot)
                                              {
                                                  return GarCourt::Contains(shot.position, 120);
                                              }),
                               levelOne.projectiles.end());
    ClearInput();
    StartStoryScene(StoryScene::GarVictory);
}

void Prototype::RetryGar()
{
    if (!garEngaged || levelOne.resolvedBosses.count(StoryEncounter::Gar))
        return;
    garEngaged = false;
    levelOne.arenaBoss = 0;
    levelOne.orderSeal = {};
    levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                          levelOne.enemies.end(),
                                          [](const LevelOne::Enemy& enemy)
                                          {
                                              return enemy.boss == StoryEncounter::Gar;
                                          }),
                           levelOne.enemies.end());
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [](const LevelOne::Projectile& shot)
                                              {
                                                  return GarCourt::Contains(shot.position, 120);
                                              }),
                               levelOne.projectiles.end());
    ResetControls();
    levelOne.health = levelOne.MaximumHealth();
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    levelOne.damageSpirit = -1;
    for (auto& member : levelOne.collection)
        member.health = 100;
    controlling = false;
    player = spirit = camera = GarCourt::Outside;
    dialoguePending = false;
    ClearInput();
    Say("결투장 입구", "F로 다시 도전하세요. 사용한 물약은 돌아오지 않습니다.");
}

bool Prototype::UpdateArena(const Chapter::Quest& quest)
{
    const auto* room = StoryRoom::ForQuest(quest.id);
    if (!room)
        return false;
    chapter.rewardPending = false;
    if (levelOne.resolvedBosses.count(room->encounter))
    {
        if (storyArena == room->encounter)
            CompleteArena();
        else
        {
            AdvanceChapter();
            autoSaveTime = 30;
        }
        return true;
    }
    if (storyArena == room->encounter)
    {
        if (const auto* enemy = levelOne.ActiveStoryEnemy(room->encounter))
            arenaFocus = enemy->position;
    }
    return true;
}

bool Prototype::InteractArena()
{
    if (controlling)
        return false;
    const auto* quest = chapter.Current();
    if (const auto* inside = StoryRoom::At(player))
    {
        if (Distance(player, StoryRoom::Entry(*inside)) >= 80)
            return false;
        if (storyArena)
        {
            Say("전투 결계", "강적을 쓰러뜨려야 귀환문이 열립니다.");
            return true;
        }
        if (quest && quest->id == inside->quest &&
            !levelOne.resolvedBosses.count(inside->encounter))
        {
            EnterArena(*inside, true);
            return true;
        }
        player = spirit = camera = inside->outside;
        ClearInput();
        autoSaveTime = 30;
        return true;
    }
    const auto* current = quest ? StoryRoom::ForQuest(quest->id) : nullptr;
    if (current && Distance(player, current->outside) < 75)
    {
        EnterArena(*current, !levelOne.resolvedBosses.count(current->encounter));
        return true;
    }
    if (!IsStoryObjective(NearbyStory()))
    {
        for (const auto& room : StoryRoom::Rooms())
        {
            if (levelOne.resolvedBosses.count(room.encounter) &&
                Distance(player, room.outside) < 65)
            {
                EnterArena(room, levelOne.CanReplayBoss(room.encounter));
                return true;
            }
        }
    }
    return false;
}

void Prototype::EnterArena(const StoryRoom::Definition& room, bool combat)
{
    if (combat)
        SaveProgress(false);
    ClearInput();
    controlling = false;
    levelOne.damageSpirit = -1;
    player = camera = StoryRoom::Entry(room);
    spirit = {player.x + 35, player.y - 20};
    if (!combat)
        return;
    if (levelOne.CanReplayBoss(room.encounter))
    {
        levelOne.replayBoss = room.encounter;
        levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                              levelOne.enemies.end(),
                                              [&room](const LevelOne::Enemy& enemy)
                                              {
                                                  return enemy.boss == room.encounter &&
                                                         enemy.health <= 0;
                                              }),
                               levelOne.enemies.end());
    }
    for (auto& enemy : levelOne.enemies)
    {
        if (enemy.boss == 0 && !enemy.weakened && StoryRoom::Contains(room, enemy.position, 16))
        {
            enemy.position = enemy.home;
            enemy.alerted = enemy.returning = false;
            enemy.phase = 0;
            enemy.trail.assign(1, enemy.home);
        }
    }
    storyArena = room.encounter;
    levelOne.arenaBoss = room.encounter;
    levelOne.EnsureBoss(room.encounter,
                        StoryRoom::Boss(room),
                        player,
                        [this](WorldPoint p)
                        {
                            return Blocked(p);
                        });
    auto* enemy = levelOne.ActiveStoryEnemy(room.encounter);
    if (!enemy || enemy->weakened)
    {
        storyArena = levelOne.arenaBoss = 0;
        levelOne.replayBoss = 0;
        player = spirit = camera = room.outside;
        Say("결계 입구", "전투 공간을 준비하지 못했습니다. 다시 시도하세요.");
        return;
    }
    arenaFocus = enemy->position;
    enemy->alerted = true;
    StartStoryScene(StoryScene::ArenaEntrance);
}

void Prototype::CompleteArena()
{
    if (!storyArena || !levelOne.ArenaDefeated(storyArena) || storyScene != StoryScene::None)
        return;
    levelOne.health = (std::max)(1.f, levelOne.health);
    levelOne.EnsureAdvancedRemnant(storyArena, arenaFocus);
    if (auto* remnant = levelOne.ActiveStoryEnemy(storyArena))
    {
        if (const auto* room = StoryRoom::ForEncounter(storyArena))
        {
            if (remnant->weakened && (Distance(remnant->position, StoryRoom::Entry(*room)) < 165 ||
                                      !StoryRoom::Contains(*room, remnant->position, -36)))
            {
                remnant->position = remnant->home = StoryRoom::Boss(*room);
                remnant->trail.assign(1, remnant->home);
            }
        }
        arenaFocus = remnant->position;
    }
    controlling = false;
    levelOne.damageSpirit = -1;
    spirit = player;
    levelOne.orderSeal = {};
    StartStoryScene(StoryScene::ArenaVictory);
}

void Prototype::RetryArena()
{
    const auto* room = StoryRoom::ForEncounter(storyArena);
    if (!room || levelOne.ArenaDefeated(storyArena))
        return;
    const int encounter = storyArena;
    if (encounter == StoryEncounter::MemoryKing)
        ResetPowerAttempt();
    ResetFinalArenaAttempt(encounter);
    levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                          levelOne.enemies.end(),
                                          [encounter](const LevelOne::Enemy& enemy)
                                          {
                                              return enemy.boss == encounter;
                                          }),
                           levelOne.enemies.end());
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [room](const LevelOne::Projectile& shot)
                                              {
                                                  return StoryRoom::Contains(
                                                      *room, shot.position, 60);
                                              }),
                               levelOne.projectiles.end());
    storyArena = levelOne.arenaBoss = 0;
    levelOne.replayBoss = 0;
    levelOne.orderSeal = {};
    ResetControls();
    levelOne.health = levelOne.MaximumHealth();
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    levelOne.damageSpirit = -1;
    for (auto& member : levelOne.collection)
        member.health = 100;
    controlling = false;
    player = spirit = camera = room->outside;
    dialoguePending = false;
    ClearInput();
    Say("결계 입구", "F로 재도전할 수 있습니다. 사용한 물약은 돌아오지 않습니다.");
}

bool Prototype::ShrineBattle() const
{
    const auto* quest = chapter.Current();
    return quest && quest->id == "C203";
}

void Prototype::RetryShrine()
{
    if (!ShrineBattle())
        return;
    for (auto& enemy : levelOne.enemies)
    {
        if (StoryEncounter::ShrineEncounter(enemy.boss) && !enemy.weakened && enemy.health > 0)
        {
            enemy.position = enemy.home;
            enemy.health = enemy.maximum;
            enemy.phase = 0;
            enemy.alerted = enemy.returning = false;
            enemy.trail.assign(1, enemy.home);
        }
    }
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [](const LevelOne::Projectile& shot)
                                              {
                                                  return World::ShrineReserved(shot.position, 120);
                                              }),
                               levelOne.projectiles.end());
    ResetControls();
    levelOne.health = levelOne.MaximumHealth();
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    levelOne.damageSpirit = -1;
    for (auto& member : levelOne.collection)
        member.health = 100;
    controlling = false;
    player = spirit = camera = StoryLayout::ShrineGate;
    dialoguePending = false;
    ClearInput();
    Say("숲 사당", "남은 목표부터 다시 도전하자. 이미 해체한 봉인틀과 제압 결과는 유지된다.");
}

bool Prototype::CanCompareSaintSeal() const
{
    return !chapter.saintSealUnderstood && chapter.step > chapter.Index("C106_RECORD") &&
           chapter.step <= chapter.Index("C108") &&
           levelOne.resolvedBosses.count(StoryEncounter::SaintBoss) == 0;
}

void Prototype::CompareSaintSeal()
{
    chapter.saintSealUnderstood = true;
    tutorials.Discover(Tutorials::SaintSeal);
    ClearInput();
    Say("결박 문양 대조",
        "장부의 봉인 문양이 감금실의 결박과 일치한다. 장부 여백에는 ‘기도가 시작되면 "
        "예배당 앞 봉인으로 주력을 보낼 것’이라고 적혀 있다.\n"
        "빛나는 봉인에 접근해 F로 끊거나, 남겨진 자를 조종해 봉인에 W 기억의 결박을 써 보자.");
    dialoguePending = true;
    autoSaveTime = 30;
}

LevelOne::Enemy* Prototype::SaintAtSeal()
{
    const auto* quest = chapter.Current();
    if (!chapter.saintSealUnderstood ||
        (levelOne.replayBoss != StoryEncounter::SaintBoss && (!quest || quest->id != "C108")))
    {
        return nullptr;
    }
    const auto saint =
        std::find_if(levelOne.enemies.begin(),
                     levelOne.enemies.end(),
                     [](const LevelOne::Enemy& enemy)
                     {
                         return enemy.boss == StoryEncounter::SaintBoss && enemy.health > 0 &&
                                !enemy.weakened &&
                                Distance(enemy.position, StoryLayout::SaintSeal) <= 360;
                     });
    return saint == levelOne.enemies.end() ? nullptr : &*saint;
}

LevelOne::Enemy* Prototype::NearbySaintSeal()
{
    if (controlling ||
        Distance(player, StoryLayout::SaintSeal) > StoryLayout::SaintSealInteractRange)
    {
        return nullptr;
    }
    auto* saint = SaintAtSeal();
    return saint && !saint->saintSealBroken ? saint : nullptr;
}

void Prototype::BreakSaintSeal(LevelOne::Enemy& saint, WorldPoint source)
{
    if (!saint.SaintSealExposed() || !LevelOne::ClearLine(source,
                                                          StoryLayout::SaintSeal,
                                                          [this](WorldPoint p)
                                                          {
                                                              return Blocked(p);
                                                          }))
    {
        return;
    }
    saint.saintSealBroken = true;
    saint.phase = LevelOne::SaintSealRecoveryPhase;
    saint.phaseTime = LevelOne::SaintSealRecovery;
    Say("봉인 파훼", "성자의 기도가 끊겼다. 지금 공격하면 더 큰 피해를 줄 수 있다.");
    messageTime = LevelOne::SaintSealRecovery;
}

bool Prototype::UpdateStoryEvent()
{
    const auto* quest = chapter.Current();
    if (!quest || (quest->id != "P007" && quest->id != "P007_SEAL"))
    {
        return false;
    }
    // This event owns its actual completion transitions; acknowledging a briefing
    // must neither spawn the boss in the road nor finish the investigation.
    chapter.rewardPending = false;
    if (quest->id == "P007" && levelOne.resolvedBosses.count(1))
    {
        levelOne.health = (std::max)(1.f, levelOne.health);
        StartStoryScene(StoryScene::RoomVictory);
    }
    return true;
}

bool Prototype::InteractStoryEvent()
{
    const auto* quest = chapter.Current();
    if (quest && quest->id == "P007_SEAL" && Distance(player, CemeteryRoom::Seal()) < 62)
    {
        StartStoryScene(StoryScene::SealDiscovery);
        return true;
    }
    if (Distance(player, CemeteryRoom::Gate()) >= 70)
    {
        return false;
    }
    if (quest && quest->id == "P007" && !cemeteryEngaged)
    {
        EnterCemetery();
    }
    else if (!cemeteryEngaged && !controlling &&
             levelOne.CanReplayBoss(StoryEncounter::EaterBoss))
    {
        EnterCemetery();
    }
    else if (!CemeteryCleared())
    {
        Say("봉인된 묘역",
            cemeteryEngaged ? "울음 먹는 자가 문을 붙잡고 있다. 먼저 격파해야 한다."
                            : "안쪽에서 울음소리가 들린다. 라엔과 첫 봉인을 마치고 돌아오자.");
    }
    else
    {
        return false;
    }
    return true;
}

void Prototype::EnterCemetery()
{
    // Keep the checkpoint outside the encounter. Saving can fail without taking
    // away the in-session retry path or overwriting another slot.
    SaveProgress(false);
    if (levelOne.CanReplayBoss(StoryEncounter::EaterBoss))
    {
        levelOne.replayBoss = StoryEncounter::EaterBoss;
        levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                              levelOne.enemies.end(),
                                              [](const LevelOne::Enemy& enemy)
                                              {
                                                  return enemy.boss == StoryEncounter::EaterBoss &&
                                                         enemy.health <= 0;
                                              }),
                               levelOne.enemies.end());
    }
    ClearInput();
    controlling = false;
    levelOne.damageSpirit = -1;
    player = CemeteryRoom::Entry();
    spirit = {player.x + 36, player.y - 15};
    levelOne.arenaBoss = 1;
    levelOne.EnsureBoss(1,
                        CemeteryRoom::Boss(),
                        player,
                        [this](WorldPoint p)
                        {
                            return Blocked(p);
                        });
    const auto boss = std::find_if(levelOne.enemies.begin(),
                                   levelOne.enemies.end(),
                                   [](const LevelOne::Enemy& enemy)
                                   {
                                       return enemy.boss == 1 && enemy.health > 0;
                                   });
    if (boss == levelOne.enemies.end())
    {
        levelOne.arenaBoss = 0;
        levelOne.replayBoss = 0;
        player = CemeteryRoom::Outside();
        spirit = player;
        Say("묘역", "전투 장소를 준비하지 못했습니다. 입구에서 다시 시도하세요.");
        return;
    }
    cemeteryEngaged = true;
    cemeteryBossPosition = boss->position;
    boss->alerted = false;
    StartStoryScene(StoryScene::RoomEntrance);
}

void Prototype::RetryCemetery()
{
    if (!cemeteryEngaged || levelOne.ArenaDefeated(StoryEncounter::EaterBoss))
    {
        return;
    }
    levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                          levelOne.enemies.end(),
                                          [](const LevelOne::Enemy& enemy)
                                          {
                                              return enemy.boss == 1;
                                          }),
                           levelOne.enemies.end());
    ResetStoryEvent();
    ResetControls();
    levelOne.health = levelOne.MaximumHealth();
    levelOne.hurtTime = levelOne.hitStop = levelOne.invulnerability = 0;
    levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    for (auto& member : levelOne.collection)
    {
        member.health = 100;
    }
    player = CemeteryRoom::Outside();
    spirit = player;
    controlling = false;
    dialoguePending = false;
    camera = player;
    ClearInput();
    Say("묘역 입구",
        "전투를 재정비했습니다. F로 다시 진입할 수 있습니다. 소모한 물약은 돌아오지 않습니다.");
}

void Prototype::ResetStoryEvent()
{
    cityEchoAnchor = -1;
    labDefenseTime = 0;
    operationDefenseActive = false;
    operationPulseTime = 0;
    ResetFinalPattern();
    finalSiblingWalk = finalRaenWalk = {};
    labEscortAnimation = {};
    storyScene = StoryScene::None;
    storySceneTime = 0;
    cemeteryBossPosition = CemeteryRoom::Boss();
    cemeteryEngaged = false;
    garEngaged = false;
    storyArena = 0;
    arenaFocus = {};
    shrineIntroShown = false;
    levelOne.arenaBoss = 0;
    levelOne.replayBoss = 0;
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [](const LevelOne::Projectile& shot)
                                              {
                                                  return CemeteryRoom::Contains(shot.position, 160);
                                              }),
                               levelOne.projectiles.end());
}

void Prototype::RestoreStoryEvent()
{
    ResetStoryEvent();
    // Older snapshots may contain the road-spawned boss or stand on a new wall.
    // Preserve completed quest IDs/rewards, but restart an unfinished fight at its gate.
    if (!CemeteryCleared())
    {
        levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(),
                                              levelOne.enemies.end(),
                                              [](const LevelOne::Enemy& enemy)
                                              {
                                                  return enemy.boss == 1;
                                              }),
                               levelOne.enemies.end());
    }
    if ((!CemeteryCleared() && CemeteryRoom::Contains(player, 15)) ||
        CemeteryRoom::Blocked(player, !CemeteryCleared()))
    {
        player = CemeteryRoom::Outside();
        spirit = player;
        controlling = false;
    }
    if (CemeteryRoom::Blocked(spirit, !CemeteryCleared()))
    {
        spirit = player;
        controlling = false;
    }
}

void Prototype::StartStoryScene(StoryScene kind)
{
    if (storyScene != StoryScene::None)
    {
        return;
    }
    storyScene = kind;
    storySceneTime = 0;
    if (kind == StoryScene::RoomVictory)
    {
        for (const auto& enemy : levelOne.enemies)
        {
            if (enemy.boss == 1)
            {
                cemeteryBossPosition = enemy.position;
                break;
            }
        }
    }
    dialoguePending = chapter.choicePending = false;
    messageTime = 0;
    pauseMenu = journal = false;
    ClearInput();
    skillEffects.clear();
    levelOne.basicStrikes.clear();
    levelOne.blessing = {};
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                              levelOne.projectiles.end(),
                                              [](const LevelOne::Projectile& shot)
                                              {
                                                  return CemeteryRoom::Contains(shot.position, 160);
                                              }),
                               levelOne.projectiles.end());
    levelOne.hitFeedback.clear();
    if (kind == StoryScene::ArenaEntrance || kind == StoryScene::ArenaVictory)
    {
        const auto* room = StoryRoom::ForEncounter(storyArena);
        if (room)
        {
            levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(),
                                                      levelOne.projectiles.end(),
                                                      [room](const LevelOne::Projectile& shot)
                                                      {
                                                          return StoryRoom::Contains(
                                                              *room, shot.position, 60);
                                                      }),
                                       levelOne.projectiles.end());
        }
    }
    if (kind == StoryScene::GarEntrance || kind == StoryScene::GarEscort ||
        kind == StoryScene::CityArrival)
    {
        levelOne.projectiles.erase(
            std::remove_if(levelOne.projectiles.begin(),
                           levelOne.projectiles.end(),
                           [kind](const LevelOne::Projectile& shot)
                           {
                               return kind == StoryScene::CityArrival
                                          ? Distance(shot.position, StoryLayout::CityGate) < 420
                                          : GarCourt::Contains(shot.position, 120);
                           }),
            levelOne.projectiles.end());
    }
    levelOne.hitStop = levelOne.hurtTime = purpleShake = domainShake = 0;
    levelOne.castTime = spiritCastPose = 0;
    protagonistStopTime = .08f;
    protagonistAnimation.moving = companionAnimation.moving = false;
}

void Prototype::UpdateStoryScene(float dt)
{
    const float elapsed = (std::max)(0.f, (std::min)(dt, .05f));
    storySceneTime += elapsed;
    time += elapsed;
    UpdateCharacterPresentation(elapsed, 0, 0, 0);
    const float duration = storyScene == StoryScene::ArenaEntrance    ? 4.5f
                           : storyScene == StoryScene::ArenaVictory   ? 4.5f
                           : storyScene == StoryScene::ShrineEntrance ? 4.f
                           : storyScene == StoryScene::ShrineVictory  ? 4.f
                           : storyScene == StoryScene::GarVictory     ? 3.5f
                           : storyScene == StoryScene::RoomEntrance   ? 3.5f
                           : storyScene == StoryScene::RoomVictory    ? 8.f
                           : storyScene == StoryScene::GarEntrance    ? 5.f
                           : storyScene == StoryScene::GarEscort      ? 4.5f
                           : storyScene == StoryScene::CityArrival    ? 9.f
                           : storyScene == StoryScene::CityConfession ? 10.f
                           : storyScene == StoryScene::LabReturnStudy ? 7.f
                           : storyScene == StoryScene::LabDeath       ? 7.f
                           : storyScene == StoryScene::LabReturn      ? 10.f
                           : storyScene == StoryScene::LabDeparture   ? 7.f
                           : storyScene == StoryScene::OperationDeparture ? 10.f
                           : storyScene == StoryScene::FinalRemember ? 7.f
                           : storyScene == StoryScene::FinalInjury ? 7.f
                           : storyScene == StoryScene::FinalTransformation ? 9.f
                           : storyScene == StoryScene::FinalStrike ? 10.f
                           : storyScene == StoryScene::FinalHomecoming ? 9.f
                           : storyScene == StoryScene::FinalCredits ? 12.f
                                                                      : 6.f;
    WorldPoint focus = cemeteryBossPosition;
    if (storyScene == StoryScene::RoomVictory && storySceneTime >= 2.8f)
    {
        focus = storySceneTime < 5.6f ? CemeteryRoom::Seal() : player;
    }
    else if (storyScene == StoryScene::SealDiscovery)
    {
        focus = CemeteryRoom::Seal();
    }
    else if (storyScene == StoryScene::GarEntrance)
    {
        focus = GarCourt::Boss;
    }
    else if (storyScene == StoryScene::GarEscort)
    {
        focus = {StoryLayout::GarPost.x + (std::min)(1.f, storySceneTime / 4.5f) * 210,
                 StoryLayout::GarPost.y};
    }
    else if (storyScene == StoryScene::CityArrival)
    {
        focus = storySceneTime < 3.f ? StoryLayout::CityGate : StoryLayout::CitySquare;
    }
    else if (storyScene == StoryScene::CityConfession)
    {
        focus = storySceneTime < 6.5f ? StoryLayout::CityRaen : StoryLayout::CityFacility;
    }
    else if (storyScene == StoryScene::LabReturnStudy || storyScene == StoryScene::LabReturn)
        focus = StoryLayout::LabReturnDevice;
    else if (storyScene == StoryScene::LabDeath)
        focus = storySceneTime < 2.5f ? StoryLayout::LabCore : player;
    else if (storyScene == StoryScene::LabDeparture)
        focus = storySceneTime < 4.f ? StoryLayout::LabSuccessor : StoryLayout::LabEntry;
    else if (storyScene == StoryScene::OperationDeparture)
        focus = storySceneTime < 4.f ? StoryLayout::OperationFinalGate : StoryLayout::OperationSiblingMark;
    else if (storyScene == StoryScene::FinalRemember)
        focus = storySceneTime < 2.2f ? StoryLayout::FinalNameGate :
                storySceneTime < 5.4f ? StoryLayout::FinalHomeSibling : StoryLayout::FinalSibling;
    else if (storyScene == StoryScene::FinalInjury)
        focus = storySceneTime < 3.5f ? StoryLayout::FinalSibling : StoryLayout::FinalWounded;
    else if (storyScene == StoryScene::FinalTransformation)
        focus = storySceneTime < 2.f ? StoryLayout::FinalGate : StoryRoom::Boss(*StoryRoom::ForEncounter(StoryEncounter::FinalCurse));
    else if (storyScene == StoryScene::FinalStrike)
        focus = StoryLayout::FinalCore;
    else if (storyScene == StoryScene::FinalHomecoming || storyScene == StoryScene::FinalCredits)
        focus = StoryLayout::FinalHome;
    else if (storyScene == StoryScene::ArenaEntrance || storyScene == StoryScene::ArenaVictory)
    {
        focus = arenaFocus;
        if (storyScene == StoryScene::ArenaVictory && storySceneTime > 3.f)
            if (const auto* room = StoryRoom::ForEncounter(storyArena))
                focus = StoryRoom::Entry(*room);
    }
    else if (storyScene == StoryScene::ShrineEntrance || storyScene == StoryScene::ShrineVictory)
    {
        focus = StoryLayout::ShrineBell;
        if (const auto* bell = levelOne.ActiveStoryEnemy(StoryEncounter::BellWraith))
            focus = bell->position;
    }
    else if (storyScene == StoryScene::GarVictory)
    {
        focus = StoryLayout::GarPost;
    }
    if ((storyScene == StoryScene::FinalRemember || storyScene == StoryScene::FinalHomecoming) &&
        Distance(camera, focus) > 2000.)
    {
        camera = focus;
        world.Stream(camera, player, width, height);
    }
    const float t = 1 - std::exp(-elapsed * 2.2f);
    camera.x += (focus.x - camera.x) * t;
    camera.y += (focus.y - camera.y) * t;
    if (storySceneTime >= duration)
    {
        FinishStoryScene();
    }
}

void Prototype::FinishStoryScene()
{
    const StoryScene finished = storyScene;
    if (finished == StoryScene::None)
    {
        return;
    }
    storyScene = StoryScene::None;
    storySceneTime = 0;
    ClearInput();
    const auto* quest = chapter.Current();
    if (finished == StoryScene::RoomEntrance)
    {
        for (auto& enemy : levelOne.enemies)
        {
            if (enemy.boss == 1 && enemy.health > 0)
            {
                enemy.alerted = true;
            }
        }
        levelOne.invulnerability = .5f;
    }
    else if (finished == StoryScene::RoomVictory)
    {
        const bool replay = levelOne.replayBoss == StoryEncounter::EaterBoss;
        levelOne.EnsureAdvancedRemnant(StoryEncounter::EaterBoss, cemeteryBossPosition);
        cemeteryEngaged = false;
        levelOne.arenaBoss = 0;
        levelOne.replayBoss = 0;
        if (replay)
            Say("재도전 성공", "울음 먹는 자의 잔영이 다시 나타났습니다. 고급 봉인권으로 포획하세요.");
        if (quest && quest->id == "P007" && levelOne.resolvedBosses.count(1))
        {
            AdvanceChapter();
            chapter.rewardPending = false;
        }
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::SealDiscovery && quest && quest->id == "P007_SEAL")
    {
        if (!levelOne.eaterSealReady)
        {
            levelOne.eaterSealReady = true;
            ++levelOne.tickets[2];
            if (auto* remnant =
                    levelOne.EnsureAdvancedRemnant(StoryEncounter::EaterBoss, CemeteryRoom::Boss()))
            {
                remnant->position = {CemeteryRoom::Seal().x - 95, CemeteryRoom::Seal().y + 75};
                remnant->home = remnant->position;
                remnant->trail.assign(1, remnant->home);
                remnant->remnantTime = -1.f;
            }
        }
        AdvanceChapter();
        // The fragments are permanent story evidence represented by this saved
        // completion step; they cannot be sold, consumed or granted a second time.
        autoSaveTime = 30;
        Say("묘역 봉인 해제",
            "고급 봉인권 1장을 얻었다. 울음 먹는 자의 잔영에 가까이서 T로 고급 봉인권을 선택하고 "
            "F로 포획할 수 있다.");
    }
    else if (finished == StoryScene::GarEntrance)
    {
        levelOne.invulnerability = .5f;
    }
    else if (finished == StoryScene::GarEscort)
    {
        Say("결투의 결과",
            "라엔: 성흔회가 가르를 후송했어. 떨어진 조사 문서에 일곱 번째 종의 경고와 외부 인계실 "
            "위치가 적혀 있다.");
        dialoguePending = true;
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::CityArrival && quest && quest->id == "C208")
    {
        player = StoryLayout::CitySquare;
        spirit = {player.x + 32, player.y + 20};
        levelOne.tickets[1] += 2;
        ++levelOne.stones;
        levelOne.gold += 35;
        AdvanceChapter();
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::CityConfession && quest && quest->id == "C307")
    {
        ++levelOne.tickets[2];
        levelOne.potions += 2;
        AdvanceChapter();
        Say("3장 완료 · 죽은 자의 도시", "라엔: 나는 그 사람의 기억을 이어받았지만, 지금의 나는 나야. 시설 안에서 동생을 구할 방법을 찾자.");
        dialoguePending = true;
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::LabReturnStudy && quest && quest->id == "C402_RETURN")
        LabAdvance("귀환 조건 확인", "짧게 남은 자아, 복구 가능한 원래 몸, 작동하는 장치가 모두 필요하다. 오래전 죽은 사람을 되살리는 힘이 아니다.");
    else if (finished == StoryScene::LabDeath && quest && quest->id == "C406" && levelOne.lab.officialDeath)
    {
        player = {StoryLayout::LabReturnDevice.x - 35, StoryLayout::LabReturnDevice.y + 40};
        spirit = {player.x + 35, player.y};
        camera = StoryLayout::LabReturnDevice;
        StartStoryScene(StoryScene::LabReturn);
        return;
    }
    else if (finished == StoryScene::LabReturn && quest && quest->id == "C406" &&
             levelOne.lab.officialDeath && !levelOne.lab.returned)
    {
        levelOne.lab.returned = levelOne.lab.raenCost = levelOne.lab.successor = 1;
        levelOne.health = levelOne.MaximumHealth();
        levelOne.invulnerability = .6f;
        for (auto& member : levelOne.collection) member.health = 100;
        levelOne.gold += 60;
        ++levelOne.tickets[2];
        ++levelOne.stones;
        LabAdvance("불씨의 귀환", "원래 몸으로 돌아왔다. 라엔은 현재 핵 일부를 내어주었고 옛 기억과 힘의 일부를 잃었다. 함께한 여행의 기억은 남아 있다.");
    }
    else if (finished == StoryScene::LabDeparture && quest && quest->id == "C407" && levelOne.lab.aftermath == 7)
    {
        player = spirit = camera = StoryLayout::CityFacility;
        LabAdvance("4장 완료 · 계승자", "성흔회 전령의 편지가 도착했다. 칠흔 도면을 해독하고 동생을 구출하는 작전을 준비할 때다.");
    }
    else if (finished == StoryScene::OperationDeparture && quest && quest->id == "C507" && levelOne.operation.assembly == 7)
    {
        levelOne.operation.opened = 1;
        player = spirit = camera = StoryLayout::OperationCentral;
        OperationAdvance("5장 완료 · 일곱 번째 종", "일곱 종의 울림이 하나가 되었다. 중앙에 남겨진 둘만의 표시가 동생이 아직 살아 있음을 말해 준다.");
    }
    else if (finished == StoryScene::FinalRemember && quest && quest->id == "C604")
    {
        levelOne.finale.remembered = 1;
        player = spirit = camera = StoryLayout::FinalNameGate;
        FinalAdvance("되찾은 이름", "준비된 피해자들의 기억 은폐가 풀렸다. 하지만 동생의 주입 장치는 여전히 작동한다.");
    }
    else if (finished == StoryScene::FinalInjury && quest && quest->id == "C605" && levelOne.finale.pipes == 3)
    {
        levelOne.finale.sibling = StoryLayout::FinalSibling;
        levelOne.finale.raen = StoryLayout::FinalWounded;
        FinalAdvance("동생과 라엔", "동생은 자아와 육체를 유지했다. 라엔도 살아 있다. 구조대와 두 사람을 안전선까지 옮기자.");
    }
    else if (finished == StoryScene::FinalTransformation && quest && quest->id == "C606" && levelOne.finale.rescue == 4)
    {
        levelOne.finale.transformed = 1;
        FinalAdvance("만인의 저주", "마자크가 스스로 변이했다. 중앙 의식장으로 돌아가 나머지 연결을 끊어야 한다.");
    }
    else if (finished == StoryScene::FinalStrike && quest && quest->id == "C608" && levelOne.finale.coreExposed)
    {
        if (auto* boss = levelOne.ActiveStoryEnemy(StoryEncounter::FinalCurse))
            levelOne.Resolve(*boss, false);
        else
        {
            ResetFinalArenaAttempt(StoryEncounter::FinalCurse);
            storyArena = levelOne.arenaBoss = 0;
            player = spirit = camera = StoryLayout::FinalGate;
            Say("중앙 의식장", "핵의 연결을 확인하지 못했다. 마지막 전투를 다시 시도하자.");
            return;
        }
        levelOne.finale.coreDestroyed = 1;
        storyArena = levelOne.arenaBoss = 0;
        levelOne.orderSeal = {};
        levelOne.gold += 200;
        levelOne.stones += 3;
        levelOne.health = (std::max)(1.f, levelOne.health);
        controlling = false;
        levelOne.damageSpirit = -1;
        player = spirit = camera = StoryLayout::FinalSafe;
        FinalAdvance("동생", "형! 이제… 우리 집에 가자. 이번에는 나도 같이 갈게.");
    }
    else if (finished == StoryScene::FinalHomecoming && quest && quest->id == "E001")
    {
        levelOne.finale.family = 1;
        player = spirit = camera = StoryLayout::FinalHome;
        FinalAdvance("부모", "둘 다… 돌아왔구나. 이제 함께 밥 먹자.");
    }
    else if (finished == StoryScene::FinalCredits && quest && quest->id == "E004" && levelOne.finale.letters == 7)
    {
        levelOne.finale.credits = 1;
        AdvanceChapter();
        Say("주흔 · 잊힌 이름", "이야기를 끝까지 함께해 주셔서 감사합니다. 이제 자유롭게 탐험할 수 있습니다.");
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::ArenaEntrance || finished == StoryScene::ShrineEntrance)
    {
        levelOne.invulnerability = .5f;
    }
    else if (finished == StoryScene::ArenaVictory)
    {
        const auto* room = StoryRoom::ForEncounter(storyArena);
        if (quest && quest->id == "C604" && storyArena == StoryEncounter::NameEater &&
            levelOne.resolvedBosses.count(StoryEncounter::NameEater))
        {
            storyArena = levelOne.arenaBoss = 0;
            player = spirit = camera = StoryLayout::FinalNameGate;
            StartStoryScene(StoryScene::FinalRemember);
            return;
        }
        if (room && levelOne.replayBoss == storyArena && levelOne.ArenaDefeated(storyArena))
        {
            storyArena = levelOne.arenaBoss = levelOne.replayBoss = 0;
            Say("재도전 성공", "보스 잔영을 다시 포획하거나 귀환문으로 나갈 수 있습니다.");
            autoSaveTime = 30;
        }
        else if (room && quest && quest->id == room->quest && levelOne.resolvedBosses.count(storyArena))
        {
            storyArena = levelOne.arenaBoss = 0;
            AdvanceChapter();
            Say("전투 종료",
                StoryEncounter::Get(room->encounter).capturable
                    ? "잔영을 포획하거나 입구의 귀환문으로 돌아가 F를 누르세요."
                    : "입구의 귀환문으로 돌아가 F를 누르고 다음 단서를 찾으세요.");
            autoSaveTime = 30;
        }
    }
    else if (finished == StoryScene::ShrineVictory && quest && quest->id == "C203")
    {
        AdvanceChapter();
        Say("잔향의 선택",
            "포획기사가 쓰러지고 종소리가 멎었다. 주령 가까이에서 F로 처분을 정하자.");
        autoSaveTime = 30;
    }
    else if (finished == StoryScene::GarVictory && quest && quest->id == "C205")
    {
        AdvanceChapter();
        Say("가르", "됐다. 널 실험자의 편이라고 단정할 수는 없겠군. 검을 내려놓겠다.");
        dialoguePending = true;
        autoSaveTime = 30;
    }
    camera = controlling ? spirit : player;
}

UIRect Prototype::StorySkipBounds() const
{
    const float w = (std::min)(220.f, (std::max)(1.f, float(width) - 32));
    return {width - w - 16, 16, w, 32};
}

void Prototype::DrawStorySceneOverlay()
{
    const float bar = (std::min)(72.f, height * .12f);
    const float bottom = (std::min)(132.f, height * .28f);
    r.Rect(0, 0, float(width), bar, Color(.015f, .018f, .025f, .96f));
    r.Rect(0, height - bottom, float(width), bottom, Color(.015f, .018f, .025f, .96f));
    std::string title, caption;
    if (storyScene == StoryScene::ArenaEntrance || storyScene == StoryScene::ArenaVictory)
    {
        if (const auto* room = StoryRoom::ForEncounter(storyArena))
        {
            title = room->name;
            caption = storyScene == StoryScene::ArenaEntrance ? room->entrance : room->victory;
            if (room->encounter == StoryEncounter::RemoteAvatar && storyScene == StoryScene::ArenaEntrance)
                caption = storySceneTime < 2.f ? "매개 주령을 통해 마자크의 목소리가 들린다. 그의 몸은 중앙에 있다."
                                               : "마자크: 그 아이가 받아들이는 주력을 봤어. 실험이 어디까지 갈지 궁금하지 않나?";
        }
    }
    else if (storyScene == StoryScene::ShrineEntrance)
    {
        title = "숲 사당 · 주령 쟁탈전";
        caption = "성흔회 포획기사와 종을 듣는 자의 공격이 맞부딪힌다. 봉인틀 두 곳을 끊어라.";
    }
    else if (storyScene == StoryScene::ShrineVictory)
    {
        title = "멎어 버린 종소리";
        caption = "포획기사가 쓰러지고 주령의 잔향이 남았다. 이제 처분을 결정할 수 있다.";
    }
    else if (storyScene == StoryScene::GarVictory)
    {
        title = "성흔기사의 항복";
        caption = "가르가 검을 내려놓는다. 결투는 끝났으나 판단의 순간이 남았다.";
    }
    else if (storyScene == StoryScene::RoomEntrance)
    {
        title = "울음을 삼킨 묘역 · 울음 먹는 자";
        caption = "문이 닫혔다. 묘비 사이에서 아이들의 울음이 한꺼번에 터져 나온다.";
    }
    else if (storyScene == StoryScene::RoomVictory)
    {
        title = "끊어진 울음";
        caption = storySceneTime < 2.8f ? "괴물의 형체가 무너지자, 삼켜졌던 울음이 흩어진다."
                  : storySceneTime < 5.6f
                      ? "울음이 사라진 자리. 석벽에 검은 봉인 자국이 드러났다."
                      : "누군가 주령을 이곳에 묶어 두었다. 남은 흔적을 조사하자.";
    }
    else if (storyScene == StoryScene::GarEntrance)
    {
        title = "성흔기사 가르";
        caption =
            storySceneTime < 2.f
                ? "가르: 주령을 부리는 힘에 휘둘리는 자인지, 네 검으로 증명해 보아라."
                : "넓은 검술과 직선 돌진을 피하자. 금빛 봉인 표식에서는 동행 주령을 이동시키자.";
    }
    else if (storyScene == StoryScene::GarEscort)
    {
        title = "성흔회의 개입";
        caption = storySceneTime < 2.f
                      ? "마지막 일격을 가하려는 순간, 성흔회 지원병이 앞을 막아선다."
                      : "지원병은 부상당한 가르를 데리고 기록소 쪽으로 물러난다.";
    }
    else if (storyScene == StoryScene::CityArrival)
    {
        title = "2장 완료 · 사냥당하는 주술사";
        caption = storySceneTime < 3.f ? "운송대장의 번호가 마침내 이 성문을 가리킨다."
                  : storySceneTime < 6.f
                      ? "종이 울리고, 성문 너머의 주령들은 싸울 기색 없이 서 있다."
                      : "라엔: 여기, 백 년 전에 끝났어야 할 도시야.";
    }
    else if (storyScene == StoryScene::CityConfession)
    {
        title = "3장 완료 · 죽은 자의 도시";
        caption = storySceneTime < 3.2f ? "초상과 기억의 핵이 같은 얼굴을 비춘다. 라엔은 오랫동안 침묵한다."
                  : storySceneTime < 6.5f ? "라엔: 여기서 죽은 사람의 기억을 내가 가지고 있어. 나는 그 기억에서 태어났지만, 그와 같은 사람은 아니야."
                                         : "기억의 핵이 시설의 문을 열었다. 마자크가 빼앗은 것의 정체를 이제 확인해야 한다.";
    }
    else if (storyScene == StoryScene::LabReturnStudy)
    {
        title = "귀환 장치 · 복구 시험";
        caption = storySceneTime < 2.4f ? "장치 안의 작은 잔광이 비어 있는 복구 틀과 반응한다."
                  : storySceneTime < 4.8f ? "라엔: 자아가 아직 남아 있어야 해. 원래 몸과 장치가 준비된 경우에만 연결할 수 있어."
                                         : "오래전에 사라진 생명을 되살리는 기술은 아니다.";
    }
    else if (storyScene == StoryScene::LabDeath)
    {
        title = "동력실의 마지막 불씨";
        caption = storySceneTime < 2.2f ? "대피로가 열리고 마지막 피해자가 안전하게 빠져나간다. 동력 핵이 파괴된다."
                  : storySceneTime < 4.7f ? "동력이 무너지자 왕의 마지막 반격이 주인공을 덮친다. 왕 역시 무너진다."
                                         : "라엔: 아직 몸은 남아 있어. 불씨가 꺼지기 전에 귀환 장치로 옮겨야 해.";
        const float blackout = (std::max)(0.f, (std::min)(.94f, (storySceneTime - 3.8f) * .8f));
        r.Rect(0, bar, float(width), height - bar - bottom, Color(.01f, .01f, .025f, blackout));
    }
    else if (storyScene == StoryScene::LabReturn)
    {
        title = "불씨의 귀환";
        caption = storySceneTime < 3.2f ? "라엔이 남은 자아와 복구 가능한 몸을 귀환 장치에 연결한다."
                  : storySceneTime < 6.8f ? "함께한 주령들이 힘을 보탠다. 라엔의 현재 핵 일부가 불씨를 원래 몸으로 이어 준다."
                                         : "의식이 끝나자 주인공이 다시 숨을 쉰다. 별도로 남은 삶의 흔적은 다른 인공 육체에 정착한다.";
    }
    else if (storyScene == StoryScene::LabDeparture)
    {
        title = "4장 완료 · 계승자";
        caption = storySceneTime < 3.5f ? "새 전승자는 주인공을 닮은 작은 습관을 보이지만, 다른 삶을 시작한다."
                                         : "라엔은 옛 노래를 잊었다. 전령의 편지가 도착한다. 이제 구조 작전을 준비할 때다.";
    }
    else if (storyScene == StoryScene::OperationDeparture)
    {
        title = "일곱 번째 종 · 중앙으로";
        caption = storySceneTime < 3.5f ? "세 중계의 울림이 멎고 일곱 종의 소리가 하나로 모인다."
                  : storySceneTime < 6.8f ? "기억의 핵과 검은 성유물의 기록이 맞물리며 중앙 통로가 열린다."
                                         : "중앙에서 희미한 두 줄의 표시가 남는다. 동생은 아직 자신을 잃지 않았다.";
    }
    else if (storyScene == StoryScene::FinalRemember)
    {
        title = "되찾은 이름";
        caption = storySceneTime < 2.2f ? "세 은폐 매개의 연결이 끊기고 이름을 삼킨 자가 사라진다."
                  : storySceneTime < 5.4f ? "벨른의 부모: 잠깐… 이 방은… 우리 아이의 방이었잖아."
                                         : "기억은 돌아왔지만 이름과 육체를 연결하는 구조가 아직 남아 있다.";
    }
    else if (storyScene == StoryScene::FinalInjury)
    {
        title = "둘 다 살아서";
        caption = storySceneTime < 3.5f ? "동생: 내 이름… 기억하고 있어. 우리 둘만의 표시도."
                  : storySceneTime < 5.5f ? "마자크의 반격을 라엔이 막으며 무릎을 꿇는다. 두 사람의 몸은 남아 있다."
                                         : "라엔: 우리 약속했잖아. 이번에는 둘 다 살아서 돌아가자.";
    }
    else if (storyScene == StoryScene::FinalTransformation)
    {
        title = "만인의 저주";
        caption = storySceneTime < 3.f ? "마자크: 내 최고의 실험을 망쳐 놓다니. 그래, 다음 그릇은 나다."
                  : storySceneTime < 6.f ? "남아 있던 일곱 흔적의 주력이 마자크의 몸으로 몰려든다."
                                         : "이미 구조된 두 사람은 안전선에서 보호받고 있다.";
    }
    else if (storyScene == StoryScene::FinalStrike)
    {
        title = "마지막 불씨";
        caption = storySceneTime < 3.4f ? "함께했던 주령들이 주인공의 주변으로 모인다."
                  : storySceneTime < 7.1f ? "하나의 힘으로 소유되는 것이 아니라 서로의 힘을 빌려 준다. 마지막 공격이 핵으로 향한다."
                                         : "마자크의 목소리가 끊긴다. 일곱 번째 종도 더 이상 울리지 않는다.";
        const float flash = (std::max)(0.f, 1.f - std::abs(storySceneTime - 7.1f) * 2.f);
        r.Rect(0, bar, float(width), height - bar - bottom, Color(.82f, .94f, 1.f, flash * .62f));
    }
    else if (storyScene == StoryScene::FinalHomecoming)
    {
        title = "돌아왔구나";
        caption = storySceneTime < 3.f ? "멀리서 벨른 마을의 불빛이 보인다. 이번에는 두 사람이 함께 걷는다."
                  : storySceneTime < 6.3f ? "부모: 둘 다… 살아서 돌아왔구나."
                                         : "동생: 응. 나 이제 집에 왔어.";
    }
    else if (storyScene == StoryScene::FinalCredits)
    {
        title = "주흔 — 잊힌 이름";
        caption = storySceneTime < 4.f ? "의식이 끝난 뒤에도 마을에는 각자의 삶이 이어진다."
                  : storySceneTime < 8.f ? "제작 · 2026GSE01     함께한 모든 이들에게"
                                         : "끝까지 플레이해 주셔서 감사합니다. 자유로운 여정은 계속됩니다.";
        const float fade = (std::min)(.92f, storySceneTime / 3.f);
        r.Rect(0, bar, float(width), height - bar - bottom, Color(.02f, .018f, .035f, fade));
    }
    else
    {
        title = "자연적으로 생긴 흔적이 아니다";
        caption = storySceneTime < 3.f ? "검은 파편에는 정교하게 새긴 봉인 문양이 남아 있다."
                                       : "고급 봉인권과 특수 봉인 파편을 확보했다. 울음 먹는 자의 "
                                         "잔영을 원한다면 포획하자.";
    }
    WrappedText(24, bar + 30, float(width) - 48, title, Color(.95f, .81f, .53f), 2);
    WrappedText(28, height - bottom + 28, float(width) - 56, caption, Color(.94f, .94f, .9f), 3);
    UIButton(StorySkipBounds(), "Space / ESC · 건너뛰기");
}

void Prototype::BindStoryArenas()
{
    static const Color palettes[] = {Color(.40f, .53f, .62f),
                                     Color(.52f, .37f, .26f),
                                     Color(.56f, .32f, .26f),
                                     Color(.36f, .55f, .42f),
                                     Color(.36f, .36f, .57f),
                                     Color(.55f, .36f, .65f),
                                     Color(.68f, .52f, .25f),
                                     Color(.36f, .67f, .76f),
                                     Color(.48f, .56f, .48f),
                                     Color(.69f, .38f, .55f),
                                     Color(.60f, .29f, .23f),
                                     Color(.48f, .39f, .67f),
                                     Color(.68f, .25f, .34f),
                                     Color(.38f, .46f, .72f)};
    const auto* current = chapter.Current();
    const auto* occupied = StoryRoom::At(player);
    for (const auto& room : StoryRoom::Rooms())
    {
        const auto b = StoryRoom::Bounds(room);
        const bool available =
            (current && current->id == room.quest) || levelOne.resolvedBosses.count(room.encounter);
        const auto outside = Screen(room.outside.x, room.outside.y);
        const auto center = Screen(b.x + b.w * .5, b.y + b.d * .5);
        const bool showOutside = !occupied && available && outside.x >= -150 &&
                                 outside.x <= width + 150 && outside.y >= -150 &&
                                 outside.y <= height + 180;
        const bool showRoom = (!occupied || occupied->encounter == room.encounter) &&
                              center.x >= -560 && center.x <= width + 560 && center.y >= -400 &&
                              center.y <= height + 400;
        if (!showOutside && !showRoom)
            continue;
        const Color accent = palettes[room.slot];
        const std::string root = "story-room/" + std::to_string(room.encounter);
        const std::string key = "story-room-v1:" + std::to_string(room.encounter);
        const auto portal = [this, accent](WorldPoint at, const std::string& name, bool locked)
        {
            const auto origin = Screen(at.x, at.y);
            if (origin.x < -150 || origin.x > width + 150 || origin.y < -150 ||
                origin.y > height + 180)
                return;
            auto p = [this, at](double x, double y, double z)
            {
                return Screen(at.x + x, at.y + y, z);
            };
            if (r.BeginCachedMesh(name, origin))
            {
                const Color stone(.29f, .31f, .33f), wood(.31f, .22f, .17f);
                for (int side = -1; side <= 1; side += 2)
                {
                    const double x = side * 36;
                    Box(at.x + x - 9, at.y - 9, 18, 18, 12, stone, stone, Color(.19f, .21f, .23f));
                    Box(at.x + x - 6, at.y - 6, 12, 12, 79, wood, accent, wood);
                    r.Line(p(x, -7, 64), p(x, -7, 38), 5, Color(.93f, .86f, .64f));
                }
                r.Line(p(-55, 0, 86), p(55, 0, 86), 8, Color(.18f, .22f, .26f));
                r.Line(p(-43, 0, 73), p(43, 0, 73), 5, accent);
                r.Line(p(0, 0, 73), p(0, 0, 61), 3, wood);
                const auto bell = p(0, 0, 54);
                r.Ellipse(bell.x, bell.y, 9, 10, Color(.69f, .57f, .33f));
                r.Ellipse(bell.x, bell.y + 6, 12, 3, Color(.81f, .71f, .43f));
                r.EndCachedMesh();
            }
            r.DrawCachedMesh(name, origin);
            const Color glow =
                locked ? Color(1.f, .65f, .25f, .75f) : Color(.42f, .95f, .84f, .75f);
            for (int i = 0; i < 24; ++i)
            {
                const double a = i * 6.2831853 / 24, c = (i + 1) * 6.2831853 / 24;
                r.Line(p(std::cos(a) * 40, std::sin(a) * 32, 2),
                       p(std::cos(c) * 40, std::sin(c) * 32, 2),
                       2,
                       glow);
            }
        };
        const auto bindPortal =
            [this, &root, &key, portal](
                WorldPoint at, const std::string& part, const std::string& title, bool locked)
        {
            const Point p = Screen(at.x, at.y);
            if (p.x < -150 || p.x > width + 150 || p.y < -150 || p.y > height + 180)
                return;
            scene.Ensure(root, "world");
            auto& node = scene.Ensure(root + "/" + part, root);
            node.SetWorldPosition({at.x, at.y, 0});
            node.layer = ActorLayer::World;
            node.footprint = {-44, -10, 88, 20, true};
            const std::string meshKey = key + ":" + part;
            node.draw = [portal, at, meshKey, locked](const Actor&)
            {
                portal(at, meshKey, locked);
            };
            auto& label = scene.Ensure(root + "/" + part + "/label", root + "/" + part);
            label.SetWorldPosition({at.x, at.y, 0});
            label.layer = ActorLayer::WorldLabel;
            label.draw = [this, at, title](const Actor&)
            {
                if (Distance(player, at) <= 240)
                    DrawWorldLabel(at, 104, title, Color(.94f, .82f, .58f));
            };
        };
        if (showOutside)
        {
            const std::string title = levelOne.CanReplayBoss(room.encounter)
                                          ? std::string(room.name) + " · F 재도전"
                                          : room.name;
            bindPortal(room.outside, "entrance", title, false);
        }
        if (!showRoom)
            continue;
        scene.Ensure(root, "world");
        auto& floor = scene.Ensure(root + "/floor", root);
        floor.layer = ActorLayer::Terrain;
        floor.depthOffset = 1.e13;
        floor.draw = [this, b, key, accent, slot = room.slot](const Actor&)
        {
            const Point origin = Screen(b.x, b.y);
            if (r.BeginCachedMesh(key + ":floor", origin))
            {
                Ground(b.x - 65, b.y - 65, b.w + 130, b.d + 130, Color(.085f, .105f, .12f));
                Ground(
                    b.x, b.y, b.w, b.d, Color(accent.r * .34f, accent.g * .34f, accent.b * .34f));
                for (int row = 0; row < int(b.d / 39); ++row)
                    for (int col = 0; col < int(b.w / 40); ++col)
                    {
                        const float t = .45f + float((row * 7 + col * 3) % 5) * .025f;
                        Ground(
                            b.x + 10 + col * 40,
                            b.y + 3 + row * 39,
                            38,
                            37,
                            Color(.09f + accent.r * t, .09f + accent.g * t, .09f + accent.b * t));
                    }
                const WorldPoint mid = {b.x + b.w * .5, b.y + b.d * .5};
                const int spokes = slot == 5 ? 8 : slot == 1 ? 4 : 6;
                for (int i = 0; i < 36; ++i)
                {
                    const double a = i * 6.2831853 / 36, c = (i + 1) * 6.2831853 / 36;
                    r.Line(Screen(mid.x + std::cos(a) * 116, mid.y + std::sin(a) * 116, 1),
                           Screen(mid.x + std::cos(c) * 116, mid.y + std::sin(c) * 116, 1),
                           2,
                           accent);
                }
                for (int i = 0; i < spokes; ++i)
                {
                    const double a = i * 6.2831853 / spokes;
                    const WorldPoint mark = {mid.x + std::cos(a) * 138, mid.y + std::sin(a) * 138};
                    Ground(mark.x - 8, mark.y - 8, 16, 16, accent);
                }
                r.EndCachedMesh();
            }
            r.DrawCachedMesh(key + ":floor", origin);
        };
        for (int side = 0; side < 4; ++side)
        {
            const bool horizontal = side < 2;
            for (int segment = 0; segment < 3; ++segment)
            {
                const double length = (horizontal ? b.w : b.d) / 3;
                const double x =
                    horizontal ? b.x + segment * length : b.x + (side == 2 ? 0 : b.w - 10);
                const double y =
                    horizontal ? b.y + (side == 0 ? 0 : b.d - 10) : b.y + segment * length;
                const double w = horizontal ? length : 10;
                const double d = horizontal ? 10 : length;
                auto& wall = scene.Ensure(
                    root + "/wall/" + std::to_string(side) + "/" + std::to_string(segment), root);
                wall.SetWorldPosition({x, y, 0});
                wall.layer = ActorLayer::World;
                wall.footprint = {0, 0, w, d, true};
                const auto meshKey =
                    key + ":wall:" + std::to_string(side) + ":" + std::to_string(segment);
                wall.draw = [this, x, y, w, d, side, segment, accent, meshKey, slot = room.slot](
                                const Actor&)
                {
                    const auto origin = Screen(x, y);
                    if (r.BeginCachedMesh(meshKey, origin))
                    {
                        const Color dark(.17f, .19f, .22f), stone(.29f, .31f, .34f);
                        Box(x, y, w, d, side == 1 ? 30 : 56, stone, dark, dark);
                        Box(x - 2, y - 2, w + 4, d + 4, side == 1 ? 32 : 59, accent, stone, dark);
                        const double px = x + w * .5, py = y + d * .5;
                        Box(px - 8, py - 8, 16, 16, side == 1 ? 42 : 79, stone, accent, dark);
                        if (side == 0 || side == 2)
                        {
                            const auto top = Screen(px, py, 75);
                            const auto bottom = Screen(px, py, 44);
                            if (slot == 1)
                            {
                                for (int i = 0; i < 4; ++i)
                                    r.Ellipse(top.x, top.y + i * 8, 3, 5, Color(.65f, .60f, .48f));
                            }
                            else if (slot == 8 || slot == 9)
                            {
                                r.Line(top, bottom, 5, Color(.23f, .20f, .22f));
                                for (int coil = 0; coil < 3; ++coil)
                                    r.Ellipse(top.x, top.y + coil * 10.f, 7, 3,
                                              slot == 9 ? Color(.81f, .36f, .53f) : Color(.44f, .78f, .67f));
                                r.Line({top.x - 8, top.y}, {bottom.x + 8, bottom.y}, 2, accent);
                            }
                            else if (slot == 7)
                            {
                                r.Quad({top.x - 13, top.y - 8}, {top.x + 13, top.y - 8},
                                       {bottom.x + 13, bottom.y + 8}, {bottom.x - 13, bottom.y + 8}, dark);
                                r.Quad({top.x - 10, top.y - 5}, {top.x + 10, top.y - 5},
                                       {bottom.x + 10, bottom.y + 5}, {bottom.x - 10, bottom.y + 5},
                                       Color(.43f, .69f, .78f));
                                r.Line({top.x - 6, top.y + 1}, {bottom.x + 6, bottom.y - 9}, 2,
                                       Color(.84f, .96f, 1.f));
                            }
                            else if (slot == 5)
                            {
                                r.Line(top, bottom, 2, dark);
                                r.Ellipse(bottom.x, bottom.y, 10, 12, Color(.65f, .53f, .30f));
                                r.Ellipse(bottom.x, bottom.y + 8, 13, 4, accent);
                            }
                            else
                            {
                                r.Quad({top.x - 8, top.y},
                                       {top.x + 8, top.y},
                                       {bottom.x + 7, bottom.y},
                                       {bottom.x - 7, bottom.y},
                                       accent);
                                r.Line({top.x, top.y + 5},
                                       {bottom.x, bottom.y - 5},
                                       2,
                                       Color(.92f, .84f, .64f));
                            }
                        }
                        r.EndCachedMesh();
                    }
                    r.DrawCachedMesh(meshKey, origin);
                };
            }
        }
        const bool locked = storyArena == room.encounter ||
            (room.encounter == StoryEncounter::Mazak && storyArena == StoryEncounter::FinalCurse);
        bindPortal(StoryRoom::Entry(room),
                   "return",
                   locked ? "결계 · 전투 중" : "귀환문 · F",
                   locked);
        if (storyScene == StoryScene::ArenaVictory && storyArena == room.encounter &&
            !StoryEncounter::Get(room.encounter).capturable && storySceneTime < 2.5f)
        {
            const int encounterId = room.encounter;
            auto& defeated = scene.Ensure<ModelActor>(root + "/defeated", root);
            defeated.SetWorldPosition({arenaFocus.x, arenaFocus.y, 0});
            defeated.layer = ActorLayer::Character;
            defeated.footprint = {0, 0, 0, 0, true};
            defeated.draw = [this, encounterId](const Actor& node)
            {
                const auto at = node.WorldPosition();
                const auto& encounter = StoryEncounter::Get(encounterId);
                const float fade = (std::max)(0.f, 1.f - storySceneTime / 2.5f);
                SpriteAnimation idle;
                idle.facing = Facing::SouthWest;
                Point feet = Screen(at.x, at.y);
                if (encounter.humanAttack >= 0)
                {
                    const CharacterModel::Parts parts{0, 4, 5, 3};
                    if (!DrawKeyedModel(npcModel,
                                        feet,
                                        encounter.size,
                                        idle,
                                        Color(.85f, .84f, .78f, fade),
                                        CharacterModel::Motion::Idle,
                                        0,
                                        &static_cast<const ModelActor&>(node).modelState,
                                        &parts))
                        populationWalkSheets[Population::Artisan].Draw(
                            r,
                            feet,
                            encounter.size,
                            idle,
                            Color(.85f, .84f, .78f, fade),
                            width,
                            height);
                }
                else if (encounter.sprite >= 0 && storyEnemySheets[encounter.sprite].Ready())
                {
                    feet.y -= storySceneTime * 8;
                    storyEnemySheets[encounter.sprite].Draw(r,
                                                            feet,
                                                            encounter.size,
                                                            idle,
                                                            Color(.77f, .78f, .92f, fade),
                                                            width,
                                                            height);
                }
            };
        }
    }
}

void Prototype::BindGarCourt()
{
    const auto b = GarCourt::Bounds;
    const auto center = Screen(b.x + b.w / 2, b.y + b.d / 2);
    if (center.x < -400 || center.x > width + 400 || center.y < -300 || center.y > height + 300)
        return;
    scene.Ensure("gar-court", "world");
    auto& floor = scene.Ensure("gar-court/floor", "gar-court");
    floor.layer = ActorLayer::Terrain;
    floor.depthOffset = 1.e13;
    floor.draw = [this, b](const Actor&)
    {
        const Point origin = Screen(b.x, b.y);
        const std::string key = "gar-court-floor-v1";
        if (r.BeginCachedMesh(key, origin))
        {
            Ground(b.x, b.y, b.w, b.d, Color(.21f, .19f, .15f));
            for (int row = 0; row < 7; ++row)
                for (int col = 0; col < 11; ++col)
                    Ground(b.x + 10 + col * 40,
                           b.y + 3 + row * 39,
                           38,
                           37,
                           Color(.36f + (col % 3) * .025f, .32f, .24f));
            const WorldPoint corners[] = {
                {b.x, b.y}, {b.x + b.w, b.y}, {b.x + b.w, b.y + b.d}, {b.x, b.y + b.d}};
            for (int i = 0; i < 4; ++i)
                r.Line(Screen(corners[i].x, corners[i].y, 1),
                       Screen(corners[(i + 1) % 4].x, corners[(i + 1) % 4].y, 1),
                       4,
                       Color(.64f, .53f, .32f));
            r.EndCachedMesh();
        }
        r.DrawCachedMesh(key, origin);
    };
    if (garEngaged)
    {
        auto& barrier = scene.Ensure("gar-court/barrier", "gar-court");
        barrier.layer = ActorLayer::Atmosphere;
        barrier.draw = [this, b](const Actor&)
        {
            const WorldPoint corners[] = {
                {b.x, b.y}, {b.x + b.w, b.y}, {b.x + b.w, b.y + b.d}, {b.x, b.y + b.d}};
            for (int i = 0; i < 4; ++i)
            {
                const auto a = corners[i], c = corners[(i + 1) % 4];
                r.Quad(Screen(a.x, a.y),
                       Screen(c.x, c.y),
                       Screen(c.x, c.y, 45),
                       Screen(a.x, a.y, 45),
                       Color(.78f, .51f, .16f, .12f));
                r.Line(Screen(a.x, a.y, 3), Screen(c.x, c.y, 3), 3, Color(.94f, .74f, .35f, .8f));
            }
        };
    }
    if (storyScene == StoryScene::GarEscort)
    {
        for (int i = 0; i < 3; ++i)
        {
            const float t = (std::max)(0.f, (std::min)(1.f, (storySceneTime - .8f) / 3.7f));
            const WorldPoint at = {StoryLayout::GarPost.x + 210 * t + (i == 0 ? 0 : 18),
                                   StoryLayout::GarPost.y + (i == 1   ? -26
                                                             : i == 2 ? 26
                                                                      : 0)};
            auto& actor =
                scene.Ensure<ModelActor>("gar-court/escort/" + std::to_string(i), "gar-court");
            actor.SetWorldPosition({at.x, at.y, 0});
            actor.layer = ActorLayer::Character;
            actor.footprint = {0, 0, 0, 0, true};
            actor.draw = [this, i](const Actor& node)
            {
                const auto at = node.WorldPosition();
                const auto feet = Screen(at.x, at.y);
                SpriteAnimation walk;
                walk.UpdateWorld(1, 0, 0, true, 1);
                walk.moving = storySceneTime > .8f;
                walk.phase = std::fmod(storySceneTime * 9.f, 8.f);
                const CharacterModel::Parts parts = i == 0   ? CharacterModel::Parts{1, 5, 3, 6}
                                                    : i == 1 ? CharacterModel::Parts{0, 0, 3, 6}
                                                             : CharacterModel::Parts{1, 6, 4, 1};
                r.Ellipse(feet.x, feet.y, 18, 6, Color(0, 0, 0, .3f));
                if (!DrawKeyedModel(npcModel,
                                    feet,
                                    i == 0 ? 94.f : 78.f,
                                    walk,
                                    Color(1, 1, 1),
                                    walk.moving ? CharacterModel::Motion::Walk
                                                : CharacterModel::Motion::Idle,
                                    walk.phase / 8.f,
                                    &static_cast<const ModelActor&>(node).modelState,
                                    &parts))
                    populationWalkSheets[Population::Hunter].Draw(
                        r, feet, i == 0 ? 94.f : 78.f, walk, Color(1, 1, 1), width, height);
            };
        }
    }
}

void Prototype::BindResearchFacility()
{
    if (chapter.step < chapter.Index("C400")) return;
    const auto center = Screen(6720, -730);
    if (center.x < -1100 || center.x > width + 1100 || center.y < -650 || center.y > height + 650)
        return;
    scene.Ensure("research-facility", "world");
    auto& floor = scene.Ensure("research-facility/floor", "research-facility");
    floor.layer = ActorLayer::Terrain;
    floor.depthOffset = 1.e13;
    floor.draw = [this](const Actor&)
    {
        const double x = 6040, y = -1130;
        const auto origin = Screen(x, y);
        if (r.BeginCachedMesh("research-facility-floor-v1", origin))
        {
            Ground(x, y, 1360, 800, Color(.09f, .12f, .14f));
            for (int row = 0; row < 12; ++row)
                for (int col = 0; col < 21; ++col)
                {
                    const float shade = float((col * 5 + row * 3) % 7) * .010f;
                    Ground(x + 12 + col * 64, y + 15 + row * 64, 62, 62,
                           Color(.17f + shade, .22f + shade, .24f + shade));
                }
            for (int col = 0; col < 20; ++col)
            {
                const double px = x + 30 + col * 64;
                r.Line(Screen(px, y + 8, 1), Screen(px + 35, y + 8, 1), 4, Color(.53f, .46f, .22f));
                r.Line(Screen(px, y + 790, 1), Screen(px + 35, y + 790, 1), 4, Color(.53f, .46f, .22f));
            }
            r.EndCachedMesh();
        }
        r.DrawCachedMesh("research-facility-floor-v1", origin);
    };
    if (storyScene == StoryScene::LabReturnStudy || storyScene == StoryScene::LabReturn)
    {
        auto& effect = scene.Ensure("research-facility/return-light", "research-facility");
        effect.layer = ActorLayer::Atmosphere;
        effect.draw = [this](const Actor&)
        {
            const auto at = StoryLayout::LabReturnDevice;
            const float glow = (std::min)(1.f, storySceneTime / 1.4f);
            for (int i = 0; i < 24; ++i)
            {
                const double angle = i * 2.39996 + storySceneTime * .8;
                const double radius = 28 + i % 4 * 9;
                const Point p = Screen(at.x + std::cos(angle) * radius, at.y + std::sin(angle) * radius,
                                       18 + std::fmod(storySceneTime * 20 + i * 9, 100.f));
                r.EnergyParticle(p, 14, 7, float(angle), Color(.56f, 1.f, .86f, glow * .58f), storySceneTime + i, true);
            }
        };
    }
    if (storyScene == StoryScene::LabReturn)
    {
        const size_t count = (std::min)(size_t(4), (std::max)(size_t(1), levelOne.collection.size()));
        for (size_t i = 0; i < count; ++i)
        {
            const double angle = i * 6.2831853 / count + .55;
            const WorldPoint at = {StoryLayout::LabReturnDevice.x + std::cos(angle) * 76,
                                   StoryLayout::LabReturnDevice.y + std::sin(angle) * 76};
            const int species = levelOne.collection.empty() ? SpiritCatalog::Forgotten : levelOne.collection[i].species;
            auto& actor = scene.Ensure<ModelActor>("research-facility/support/" + std::to_string(i), "research-facility");
            actor.SetWorldPosition({at.x, at.y, 0});
            actor.layer = ActorLayer::Character;
            actor.footprint = {0, 0, 0, 0, true};
            actor.draw = [this, species](const Actor& node)
            {
                const auto p = node.WorldPosition();
                const auto feet = Screen(p.x, p.y);
                SpriteAnimation idle;
                if (!DrawSpiritModel(species, feet, SpiritCatalog::Get(species).size, idle,
                    Color(.76f, .94f, 1.f), time, -1, &static_cast<const ModelActor&>(node).modelState))
                    spiritSheets[species].Draw(r, feet, SpiritCatalog::Get(species).size, idle,
                                               Color(.76f, .94f, 1.f), width, height);
            };
        }
    }
}

void Prototype::BindCityEntrance()
{
    if (chapter.step < chapter.Index("C208"))
        return;
    const auto plaza = Screen(2335, -842);
    if (plaza.x < -680 || plaza.x > width + 680 || plaza.y < -420 || plaza.y > height + 420)
        return;
    scene.Ensure("city-preview", "world");
    auto& floor = scene.Ensure("city-preview/floor", "city-preview");
    floor.layer = ActorLayer::Terrain;
    floor.depthOffset = 1.e13;
    floor.draw = [this](const Actor&)
    {
        const double x = 2000, y = -1235;
        const Point origin = Screen(x, y);
        const std::string key = "dead-city-floor-v2";
        if (r.BeginCachedMesh(key, origin))
        {
            Ground(x, y, 670, 785, Color(.13f, .17f, .18f));
            for (int row = 0; row < 19; ++row)
                for (int col = 0; col < 16; ++col)
                {
                    const float tone = float((col * 7 + row * 3) % 5) * .012f;
                    Ground(x + 12 + col * 40,
                           y + 12 + row * 40,
                           38,
                           38,
                           Color(.25f + tone, .30f + tone, .31f + tone));
                }
            r.EndCachedMesh();
        }
        r.DrawCachedMesh(key, origin);
    };
    if (chapter.step >= chapter.Index("C300") && CharacterInView(StoryLayout::CityBaker, 100))
    {
        auto& bakery = scene.Ensure("city-preview/bakery", "city-preview");
        bakery.SetWorldPosition({2168, -674, 0});
        bakery.layer = ActorLayer::World;
        bakery.footprint = {0, 0, 42, 26, true};
        bakery.draw = [this](const Actor& node)
        {
            const auto at = node.WorldPosition();
            const auto origin = Screen(at.x, at.y);
            if (r.BeginCachedMesh("dead-city-bakery-v1", origin))
            {
                Box(at.x, at.y, 42, 26, 35, Color(.45f, .34f, .26f), Color(.31f, .24f, .19f), Color(.22f, .17f, .16f));
                Box(at.x + 5, at.y + 4, 32, 18, 43, Color(.52f, .39f, .30f), Color(.37f, .29f, .23f), Color(.24f, .19f, .18f));
                Box(at.x + 7, at.y + 6, 9, 9, 61, Color(.35f, .28f, .24f), Color(.24f, .21f, .19f), Color(.18f, .15f, .12f));
                const auto hearth = Screen(at.x + 35, at.y + 20, 16);
                r.Ellipse(hearth.x, hearth.y, 9, 10, Color(.12f, .07f, .055f));
                r.Ellipse(hearth.x, hearth.y + 3, 6, 4, Color(.88f, .42f, .16f));
                Box(at.x + 44, at.y + 3, 30, 19, 22, Color(.54f, .36f, .20f), Color(.34f, .22f, .12f), Color(.23f, .15f, .09f));
                for (int i = 0; i < 3; ++i)
                {
                    const auto loaf = Screen(at.x + 48 + i * 9., at.y + 11, 25);
                    r.Ellipse(loaf.x, loaf.y, 5, 3, Color(.86f, .58f, .28f));
                }
                r.EndCachedMesh();
            }
            r.DrawCachedMesh("dead-city-bakery-v1", origin);
        };
    }
    if (storyScene == StoryScene::CityArrival && storySceneTime > 1.5f && storySceneTime < 6.f)
    {
        auto& sound = scene.Ensure("city-preview/bell-echo", "city-preview");
        sound.layer = ActorLayer::Atmosphere;
        sound.draw = [this](const Actor&)
        {
            const auto at = StoryLayout::CityGate;
            const float phase = std::fmod((storySceneTime - 1.5f) * .7f, 1.f);
            for (int ring = 0; ring < 2; ++ring)
            {
                const float t = std::fmod(phase + ring * .5f, 1.f);
                const double radius = 28 + 125 * t;
                for (int i = 0; i < 24; ++i)
                {
                    const double a = i * 6.2831853 / 24, b = (i + 1) * 6.2831853 / 24;
                    r.Line(Screen(at.x + std::cos(a) * radius, at.y + std::sin(a) * radius, 8),
                           Screen(at.x + std::cos(b) * radius, at.y + std::sin(b) * radius, 8),
                           2,
                           Color(.66f, .85f, .93f, (1 - t) * .38f));
                }
            }
        };
    }
    if (storyScene == StoryScene::CityConfession)
    {
        auto& memory = scene.Ensure("city-preview/memory-core", "city-preview");
        memory.layer = ActorLayer::Atmosphere;
        memory.draw = [this](const Actor&)
        {
            const auto at = storySceneTime < 6.5f ? StoryLayout::CityRaen : StoryLayout::CityFacility;
            for (int i = 0; i < 16; ++i)
            {
                const float a = i * 2.39996f + storySceneTime;
                const Point p = Screen(at.x + std::cos(a) * 35, at.y + std::sin(a) * 35, 25 + i * 4);
                r.EnergyParticle(p, 12, 5, a, Color(.55f, .85f, 1.f, .48f), storySceneTime + i, true);
            }
        };
    }
    if (chapter.step >= chapter.Index("C300"))
        return;
    const WorldPoint sites[] = {{2270, -640}, {2430, -645}};
    const int species[] = {SpiritCatalog::Forgotten, SpiritCatalog::Pilgrim};
    for (int i = 0; i < 2; ++i)
    {
        const auto at = sites[i];
        if (!CharacterInView(at, 96))
            continue;
        scene.Ensure("city-preview", "world");
        auto& actor = scene.Ensure<ModelActor>("city-preview/" + std::to_string(i), "city-preview");
        actor.SetWorldPosition({at.x, at.y, 0});
        actor.layer = ActorLayer::Character;
        actor.footprint = {0, 0, 0, 0, true};
        const int kind = species[i];
        actor.draw = [this, kind](const Actor& node)
        {
            const auto pos = node.WorldPosition();
            const auto feet = Screen(pos.x, pos.y);
            SpriteAnimation idle;
            idle.facing = Facing::SouthWest;
            if (!DrawSpiritModel(kind,
                                 feet,
                                 76,
                                 idle,
                                 Color(.85f, 1.f, .95f),
                                 time,
                                 -1,
                                 &static_cast<const ModelActor&>(node).modelState))
                spiritSheets[kind].Draw(r, feet, 76, idle, Color(.85f, 1.f, .95f), width, height);
        };
    }
}

void Prototype::BindOperationBase()
{
    if (chapter.step < chapter.Index("C500")) return;
    const WorldObject zones[] = {{0, 7500, -1130, 1400, 800, 0}, {0, 9200, -900, 450, 470, 0}};
    for (int i = 0; i < 2; ++i)
    {
        if (i == 1 && chapter.step >= chapter.Index("C600"))
            continue;
        const auto b = zones[i];
        const auto center = Screen(b.x + b.w * .5, b.y + b.d * .5);
        if (center.x < -1000 || center.x > width + 1000 || center.y < -750 || center.y > height + 750)
            continue;
        const std::string key = "operation-floor-v1:" + std::to_string(i);
        scene.Ensure("operation", "world");
        auto& floor = scene.Ensure(key, "operation");
        floor.layer = ActorLayer::Terrain;
        floor.depthOffset = 1.e13;
        floor.draw = [this, b, key, i](const Actor&)
        {
            const Point origin = Screen(b.x, b.y);
            if (r.BeginCachedMesh(key, origin))
            {
                Ground(b.x, b.y, b.w, b.d, i == 0 ? Color(.18f, .20f, .23f) : Color(.12f, .11f, .20f));
                for (double y = b.y + 4; y + 55 < b.y + b.d; y += 58)
                    for (double x = b.x + 4; x + 55 < b.x + b.w; x += 58)
                        Ground(x, y, 54, 54, i == 0 ? Color(.30f, .33f, .34f) : Color(.22f, .20f, .32f));
                const Color border(.64f, .47f, .32f);
                const WorldPoint corners[] = {{b.x, b.y}, {b.x + b.w, b.y}, {b.x + b.w, b.y + b.d}, {b.x, b.y + b.d}};
                for (int j = 0; j < 4; ++j)
                    r.Line(Screen(corners[j].x, corners[j].y, 1),
                           Screen(corners[(j + 1) % 4].x, corners[(j + 1) % 4].y, 1), 3, border);
                r.EndCachedMesh();
            }
            r.DrawCachedMesh(key, origin);
        };
    }
    if (operationDefenseActive && Distance(camera, StoryLayout::OperationDefense) < 900.)
    {
        scene.Ensure("operation", "world");
        auto& pulse = scene.Ensure("operation/defense-pulse", "operation");
        pulse.layer = ActorLayer::Atmosphere;
        pulse.draw = [this](const Actor&)
        {
            const auto at = StoryLayout::OperationDefense;
            const bool outer = levelOne.operation.defended % 2 == 0;
            const float phase = operationPulseTime / OperationPulseDuration;
            const Color safe(.26f, .94f, .65f, .9f), danger(.96f, .31f, .32f, .65f);
            auto ring = [&](double radius, Color color, float thickness)
            {
                for (int i = 0; i < 32; ++i)
                {
                    const double a = i * 6.2831853 / 32, b = (i + 1) * 6.2831853 / 32;
                    r.Line(Screen(at.x + std::cos(a) * radius, at.y + std::sin(a) * radius, 3),
                           Screen(at.x + std::cos(b) * radius, at.y + std::sin(b) * radius, 3), thickness, color);
                }
            };
            ring(145, danger, 2);
            ring(outer ? 55 : 45, safe, 4);
            if (outer) ring(112, safe, 4);
            ring(outer ? 48 * phase : 145 - 95 * phase, danger, 3 + phase * 4);
        };
    }
}

void Prototype::BindFinalWorld()
{
    using namespace StoryLayout;
    if (chapter.step < chapter.Index("C600")) return;
    const WorldObject zone = {0, 9200, -1150, 1700, 820, 0};
    const auto center = Screen(zone.x + zone.w * .5, zone.y + zone.d * .5);
    if (center.x >= -1400 && center.x <= width + 1400 && center.y >= -1100 && center.y <= height + 1100)
    {
        scene.Ensure("final-world", "world");
        auto& floor = scene.Ensure("final-world/floor", "final-world");
        floor.layer = ActorLayer::Terrain;
        floor.depthOffset = 1.e13;
        floor.draw = [this, zone](const Actor&)
        {
            const auto origin = Screen(zone.x, zone.y);
            const std::string key = "final-world-floor-v1";
            if (r.BeginCachedMesh(key, origin))
            {
                Ground(zone.x, zone.y, zone.w, zone.d, Color(.11f, .12f, .20f));
                for (int i = 0; i < 3; ++i)
                {
                    const auto anchor = FinalAnchors[i];
                    const Color tones[] = {Color(.36f, .30f, .23f), Color(.32f, .27f, .41f), Color(.35f, .39f, .42f)};
                    for (int row = -3; row <= 3; ++row)
                        for (int col = -3; col <= 3; ++col)
                            Ground(anchor.x + col * 45 - 20, anchor.y + row * 45 - 20, 42, 42, tones[i]);
                }
                for (double x = 10020; x < 10850; x += 54)
                    for (double y = -1110; y < -375; y += 54)
                        Ground(x, y, 51, 51, Color(.27f, .22f, .35f));
                r.EndCachedMesh();
            }
            r.DrawCachedMesh(key, origin);
        };
    }
    if (storyArena == StoryEncounter::FinalCurse && chapter.Current() && chapter.Current()->id == "C607")
    {
        scene.Ensure("final-world", "world");
        auto& warning = scene.Ensure("final-world/ritual-warning", "final-world");
        warning.layer = ActorLayer::Atmosphere;
        warning.draw = [this](const Actor&)
        {
            const auto at = StoryLayout::FinalRitualCenter;
            const double bonus = FinalSafeBonus();
            const float pulse = finalPatternTime / FinalPatternDuration();
            const Color danger(1.f, .20f, .31f, .48f + pulse * .48f), safe(.30f, .98f, .70f, .92f);
            const auto ring = [&](WorldPoint p, double radius, Color color)
            {
                for (int i = 0; i < 32; ++i)
                {
                    const double a = i * 6.2831853 / 32, b = (i + 1) * 6.2831853 / 32;
                    r.Line(Screen(p.x + std::cos(a) * radius, p.y + std::sin(a) * radius, 3),
                           Screen(p.x + std::cos(b) * radius, p.y + std::sin(b) * radius, 3), 3, color);
                }
            };
            const auto line = [&](double x, double y, double xx, double yy, Color color)
            {
                r.Line(Screen(at.x + x, at.y + y, 3), Screen(at.x + xx, at.y + yy, 3), 3, color);
            };
            if (finalPattern == 0)
            {
                const double d = 54 - bonus;
                line(-d, -275, -d, 275, danger); line(d, -275, d, 275, danger);
                line(-375, -d, 375, -d, danger); line(-375, d, 375, d, danger);
            }
            else if (finalPattern == 1)
            {
                const double d = 75 - bonus;
                line(-275 + d, -275, 275 + d, 275, danger);
                line(-275 - d, -275, 275 - d, 275, danger);
                line(275 - d, -275, -275 - d, 275, danger);
                line(275 + d, -275, -275 + d, 275, danger);
            }
            else if (finalPattern == 2) ring(at, 126 + bonus, safe);
            else if (finalPattern == 3) ring(at, 158 - bonus, danger);
            else if (finalPattern == 4)
                for (const auto& node : StoryLayout::FinalSeals) ring(node, 83 + bonus, safe);
            else if (finalPattern == 5)
            {
                ring(at, 82 + bonus, danger);
                ring(at, 205 - bonus, danger);
            }
            else ring({at.x, -1755}, 125 + bonus, safe);
        };
    }
    if (storyScene == StoryScene::FinalInjury && storySceneTime >= 3.1f && storySceneTime <= 5.6f)
    {
        scene.Ensure("final-world", "world");
        auto& effect = scene.Ensure("final-world/protective-flash", "final-world");
        effect.layer = ActorLayer::Atmosphere;
        effect.draw = [this](const Actor&)
        {
            const float t = (storySceneTime - 3.1f) / 2.5f;
            const float alpha = (std::max)(0.f, 1.f - std::abs(2 * t - 1));
            const auto at = StoryLayout::FinalWounded;
            r.Line(Screen(at.x + 100, at.y - 60, 58), Screen(at.x, at.y, 38), 10, Color(.86f, .25f, .60f, alpha));
            for (int i = 0; i < 12; ++i)
            {
                const double a = i * 2.39996;
                const auto p = Screen(at.x + std::cos(a) * t * 52, at.y + std::sin(a) * t * 52, 25 + i % 4 * 14);
                r.EnergyParticle(p, 12, 6, float(a), Color(.60f, .90f, 1.f, alpha), storySceneTime + i, true);
            }
        };
    }
    if (storyScene == StoryScene::FinalTransformation && storySceneTime >= 2.f)
    {
        scene.Ensure("final-world", "world");
        const WorldPoint at = StoryRoom::Boss(*StoryRoom::ForEncounter(StoryEncounter::FinalCurse));
        auto& actor = scene.Ensure<ModelActor>("final-world/transformation", "final-world");
        actor.SetWorldPosition({at.x, at.y, 0});
        actor.layer = ActorLayer::Character;
        actor.footprint = {0, 0, 0, 0, true};
        actor.draw = [this](const Actor& node)
        {
            const auto at = node.WorldPosition();
            const float growth = (std::max)(.3f, (std::min)(1.f, (storySceneTime - 2.f) / 4.f));
            SpriteAnimation idle;
            const auto foot = Screen(at.x, at.y);
            if (!DrawSpiritModel(SpiritCatalog::Eater, foot, 184 * growth, idle, Color(.77f, .32f, .91f), time, -1,
                &static_cast<const ModelActor&>(node).modelState))
                spiritSheets[SpiritCatalog::Eater].Draw(r, foot, 184 * growth, idle, Color(.77f, .32f, .91f), width, height);
            for (int i = 0; i < 18; ++i)
            {
                const double a = i * 2.39996 + storySceneTime * 1.8;
                const auto p = Screen(at.x + std::cos(a) * 68, at.y + std::sin(a) * 68, 26 + i % 6 * 20);
                r.EnergyParticle(p, 15, 8, float(a), Color(.76f, .32f, .94f, .72f), storySceneTime + i, true);
            }
        };
    }
    if (storyScene == StoryScene::FinalStrike)
    {
        scene.Ensure("final-world", "world");
        const size_t count = (std::min)(size_t(4), levelOne.collection.size());
        for (size_t i = 0; i < count; ++i)
        {
            const double a = i * 6.2831853 / count + .4;
            const WorldPoint at = {FinalCore.x + std::cos(a) * 100, FinalCore.y + 55 + std::sin(a) * 46};
            const int species = levelOne.collection[i].species;
            auto& actor = scene.Ensure<ModelActor>("final-world/support/" + std::to_string(i), "final-world");
            actor.SetWorldPosition({at.x, at.y, 0});
            actor.layer = ActorLayer::Character;
            actor.footprint = {0, 0, 0, 0, true};
            actor.draw = [this, species](const Actor& node)
            {
                const auto at = node.WorldPosition();
                const auto foot = Screen(at.x, at.y);
                SpriteAnimation idle;
                if (!DrawSpiritModel(species, foot, SpiritCatalog::Get(species).size, idle, Color(.72f, .92f, 1.f), time, -1,
                    &static_cast<const ModelActor&>(node).modelState))
                    spiritSheets[species].Draw(r, foot, SpiritCatalog::Get(species).size, idle, Color(.72f, .92f, 1.f), width, height);
            };
        }
        auto& effect = scene.Ensure("final-world/last-strike", "final-world");
        effect.layer = ActorLayer::Atmosphere;
        effect.draw = [this](const Actor&)
        {
            const auto core = StoryLayout::FinalCore;
            const float glow = (std::min)(1.f, storySceneTime / 6.f);
            if (storySceneTime > 3.2f && storySceneTime < 7.4f)
            {
                r.Line(Screen(player.x, player.y, 45), Screen(core.x, core.y, 32), 16 * glow, Color(.60f, .81f, 1.f, .65f));
                r.Line(Screen(player.x, player.y, 45), Screen(core.x, core.y, 32), 5 * glow, Color(.96f, .98f, 1.f));
            }
            for (int i = 0; i < 28; ++i)
            {
                const double a = i * 2.39996 + storySceneTime * 1.1;
                const double radius = 24 + (i % 6) * 12 * (1.f - .65f * glow);
                const auto p = Screen(core.x + std::cos(a) * radius, core.y + std::sin(a) * radius, 20 + i % 5 * 14);
                r.EnergyParticle(p, 16, 6, float(a), Color(.66f, .89f, 1.f, glow * .8f), storySceneTime + i, true);
            }
        };
    }
}

void Prototype::BindCemeteryRoom()
{
    const auto b = CemeteryRoom::Bounds();
    const Point center = Screen(b.x + b.w * .5, b.y + b.d * .5);
    const double horizontal = (b.w + b.d) * .425 + 80;
    const double vertical = (b.w + b.d) * .215;
    if (center.x + horizontal < -96 || center.x - horizontal > width + 96 ||
        center.y + vertical < -96 || center.y - vertical - 130 > height + 96)
    {
        return;
    }
    scene.Ensure("cemetery", "world");
    auto& floor = scene.Ensure("cemetery/floor", "cemetery");
    floor.layer = ActorLayer::Terrain;
    floor.depthOffset = 1.e13;
    floor.draw = [this, b](const Actor&)
    {
        const Point origin = Screen(b.x, b.y);
        const std::string key = "cemetery:floor-v2";
        if (r.BeginCachedMesh(key, origin))
        {
            Ground(b.x, b.y, b.w, b.d, Color(.13f, .17f, .17f));
            for (int row = 0; row < int(b.d / 40); ++row)
            {
                for (int col = 0; col < int(b.w / 40); ++col)
                {
                    const double x = b.x + col * 40 + 1, y = b.y + row * 40 + 1;
                    const float tone = float((row * 7 + col * 3) % 5) * .012f;
                    Ground(x, y, 38, 38, Color(.23f + tone, .26f + tone, .25f + tone));
                    if ((row + col) % 4 == 0)
                    {
                        r.Line(Screen(x + 5, y + 7),
                               Screen(x + 29, y + 24),
                               1,
                               Color(.10f, .14f, .14f));
                    }
                }
            }
            r.EndCachedMesh();
        }
        r.DrawCachedMesh(key, origin);
    };
    const auto& scenery = CemeteryRoom::Scenery();
    for (size_t i = 0; i < scenery.size(); ++i)
    {
        const auto o = scenery[i];
        auto& actor = scene.Ensure("cemetery/stone/" + std::to_string(i), "cemetery");
        actor.SetWorldPosition({o.x, o.y, 0});
        actor.layer = ActorLayer::World;
        actor.footprint = {0, 0, o.w, o.d, true};
        actor.draw = [this, o, i](const Actor&)
        {
            const Point origin = Screen(o.x, o.y);
            const std::string key = "cemetery:stone-v2:" + std::to_string(i);
            if (r.BeginCachedMesh(key, origin))
            {
                if (o.kind == 2)
                {
                    Stone({2, o.x, o.y, o.w, o.d, o.h}, 1);
                }
                else
                {
                    Box(o.x,
                        o.y,
                        o.w,
                        o.d,
                        o.h,
                        Color(.35f, .38f, .37f),
                        Color(.23f, .27f, .27f),
                        Color(.16f, .20f, .21f));
                    Box(o.x - 2,
                        o.y - 2,
                        o.w + 4,
                        o.d + 4,
                        8,
                        Color(.40f, .42f, .39f),
                        Color(.29f, .31f, .30f),
                        Color(.22f, .25f, .25f));
                    for (double z = 15; z < o.h; z += 17)
                    {
                        r.Line(Screen(o.x, o.y + o.d, z),
                               Screen(o.x + o.w, o.y + o.d, z),
                               1,
                               Color(.11f, .15f, .15f));
                        for (double x = o.x + 16 + int(z / 17) % 2 * 16; x < o.x + o.w; x += 32)
                        {
                            r.Line(Screen(x, o.y + o.d, z - 14),
                                   Screen(x, o.y + o.d, z),
                                   1,
                                   Color(.13f, .17f, .17f));
                        }
                    }
                }
                r.EndCachedMesh();
            }
            r.DrawCachedMesh(key, origin);
        };
    }
    const auto opening = CemeteryRoom::GateFootprint();
    auto& gate = scene.Ensure("cemetery/gate", "cemetery");
    gate.SetWorldPosition({opening.x, opening.y, 0});
    gate.layer = ActorLayer::World;
    gate.footprint = {0, 0, opening.w, opening.d, true};
    gate.draw = [this, opening](const Actor&)
    {
        const double y = opening.y + opening.d * .5;
        r.Line(Screen(opening.x - 4, y, opening.h),
               Screen(opening.x + opening.w + 4, y, opening.h),
               7,
               Color(.30f, .23f, .19f));
        if (!CemeteryCleared())
        {
            for (int i = 0; i < 14; ++i)
            {
                const double x = opening.x + 3 + i * (opening.w - 6) / 13;
                r.Line(Screen(x, y, 5), Screen(x, y, opening.h - 8), 3, Color(.24f, .20f, .20f));
            }
            r.Line(Screen(opening.x, y, 24),
                   Screen(opening.x + opening.w, y, 24),
                   4,
                   Color(.35f, .25f, .21f));
            r.Line(Screen(opening.x, y, 60),
                   Screen(opening.x + opening.w, y, 60),
                   4,
                   Color(.35f, .25f, .21f));
        }
    };
    auto& label = scene.Ensure("cemetery/label", "cemetery");
    label.layer = ActorLayer::WorldLabel;
    label.SetWorldPosition({CemeteryRoom::Gate().x, CemeteryRoom::Gate().y, 0});
    label.draw = [this](const Actor&)
    {
        if (Distance(player, CemeteryRoom::Gate()) < 220)
        {
            DrawWorldLabel(CemeteryRoom::Gate(), 94,
                           levelOne.CanReplayBoss(StoryEncounter::EaterBoss) && !cemeteryEngaged
                               ? "울음을 삼킨 묘역 · F 재도전"
                               : "울음을 삼킨 묘역",
                           Color(.85f, .76f, .58f));
        }
    };
    if (storyScene == StoryScene::RoomVictory && storySceneTime < 2.8f)
    {
        auto& remains = scene.Ensure<ModelActor>("cemetery/departure", "cemetery");
        remains.SetWorldPosition({cemeteryBossPosition.x, cemeteryBossPosition.y, 0});
        remains.layer = ActorLayer::Character;
        remains.footprint = {0, 0, 0, 0, true};
        remains.draw = [this](const Actor& node)
        {
            const float fade = (std::max)(0.f, 1 - storySceneTime / 2.8f);
            SpriteAnimation animation;
            animation.facing = Facing::SouthWest;
            const Point at =
                Screen(cemeteryBossPosition.x, cemeteryBossPosition.y, storySceneTime * 8);
            const Color tint(.7f, .8f, .9f, fade);
            if (!DrawSpiritModel(SpiritCatalog::Eater,
                                 at,
                                 125,
                                 animation,
                                 tint,
                                 time,
                                 -1,
                                 &static_cast<const ModelActor&>(node).modelState))
            {
                spiritSheets[SpiritCatalog::Eater].Draw(r, at, 125, animation, tint, width, height);
            }
        };
    }
}
