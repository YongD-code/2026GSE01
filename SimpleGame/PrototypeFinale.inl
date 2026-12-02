// The final story uses independent checkpoints for combat, rescue, and homecoming.
SpriteAnimation finalSiblingWalk, finalRaenWalk;
int finalPattern = 0, finalPatternMask = 0;
float finalPatternTime = 0.f;

bool IsFinalTask(const Chapter::Quest& quest) const
{
    return quest.trigger == "final_tasks";
}

bool IsFinalChapter(const Chapter::Quest& quest) const
{
    return quest.id.size() >= 2 && quest.id[0] == 'C' && quest.id[1] == '6';
}

bool FinalNeedsEntrance(const Chapter::Quest& quest) const
{
    return (IsFinalChapter(quest) || quest.id == "E001") &&
           !World::FinalReserved(player) && !StoryRoom::At(player);
}

WorldPoint FinalObjectivePosition(const Chapter::Quest& quest) const
{
    using namespace StoryLayout;
    const auto& f = levelOne.finale;
    if (FinalNeedsEntrance(quest))
        return World::OperationReserved(player) ? OperationFinalGate : OperationGate;
    if (quest.id == "C600") return FinalAnchors[CityNextBit(f.anchors)];
    if (quest.id == "C601") return FinalEcho;
    if (quest.id == "C602") return FinalPlan[CityNextBit(f.plan)];
    if (quest.id == "C604")
    {
        if (storyArena != StoryEncounter::NameEater) return FinalNameGate;
        if (f.nameLinks != 7) return FinalNameLinks[CityNextBit(f.nameLinks)];
        if (const auto* enemy = levelOne.ActiveStoryEnemy(StoryEncounter::NameEater))
            return enemy->position;
        return StoryRoom::Boss(*StoryRoom::ForEncounter(StoryEncounter::NameEater));
    }
    if (quest.id == "C605") return FinalPipes[(std::min)(2, f.pipes)];
    if (quest.id == "C605_RESCUE")
    {
        const WorldPoint points[] = {FinalWard, FinalSibling, FinalSafe, FinalAid};
        return points[(std::min)(3, f.rescue)];
    }
    if (quest.id == "C607")
    {
        if (storyArena != StoryEncounter::FinalCurse) return FinalGate;
        if (f.seals != 7) return FinalSeals[CityNextBit(f.seals)];
        if (const auto* enemy = levelOne.ActiveStoryEnemy(StoryEncounter::FinalCurse))
            return enemy->position;
        return FinalCore;
    }
    if (quest.id == "C608") return FinalCore;
    if (quest.id == "E001") return FinalSafe;
    if (quest.id == "E002") return (f.recovery & 1) ? FinalHomeRaen : FinalHomeSibling;
    if (quest.id == "E003") return FinalHomeSuccessor;
    if (quest.id == "E004") return FinalLetters[CityNextBit(f.letters)];
    return quest.destination;
}

std::pair<int, int> FinalTaskProgress(const Chapter::Quest& quest) const
{
    const auto& f = levelOne.finale;
    if (quest.id == "C600") return {CityCountBits(f.anchors), 3};
    if (quest.id == "C601") return {f.echoChoice != 0, 1};
    if (quest.id == "C602") return {CityCountBits(f.plan), 3};
    if (quest.id == "C604") return {CityCountBits(f.nameLinks) + f.remembered, 4};
    if (quest.id == "C605") return {f.pipes, 3};
    if (quest.id == "C605_RESCUE") return {f.rescue, 4};
    if (quest.id == "C606") return {f.transformed, 1};
    if (quest.id == "C607") return {CityCountBits(f.seals) + f.coreExposed, 4};
    if (quest.id == "C608") return {f.coreDestroyed, 1};
    if (quest.id == "E001") return {f.family, 1};
    if (quest.id == "E002") return {CityCountBits(f.recovery), 2};
    if (quest.id == "E003") return {f.successorSeen, 1};
    return {CityCountBits(f.letters), 3};
}

const char* FinalPatternName() const
{
    static const char* names[] = {"전쟁 · 십자 참격", "배신 · 엇갈린 환영", "기아 · 밀려오는 공허",
        "질병 · 오염의 중심", "신앙 · 세 성흔", "사랑 · 집착의 고리", "죽음 · 마지막 종"};
    return names[(std::max)(0, (std::min)(6, finalPattern))];
}

float FinalSafeBonus() const
{
    return 8.f * CityCountBits(levelOne.operation.support) +
           (levelOne.finale.echoChoice == 2 ? 8.f : 0.f);
}

float FinalPatternDuration() const
{
    return 3.35f + .35f * CityCountBits(levelOne.operation.support) +
           (levelOne.finale.echoChoice == 2 ? .25f : 0.f);
}

std::string FinalObjectiveText(const Chapter::Quest& quest) const
{
    const auto& f = levelOne.finale;
    if (FinalNeedsEntrance(quest)) return "성흔회 통로를 통해 중앙 기억 세계로 진입 · F";
    if (quest.id == "C604")
        return storyArena != StoryEncounter::NameEater ? "은폐 의식실 입구에서 F" :
               f.nameLinks != 7 ? "세 은폐 매개 차단 · " + std::to_string(CityCountBits(f.nameLinks)) + "/3" :
               "이름을 삼킨 자 격파 · 육체 주입은 아직 남아 있음";
    if (quest.id == "C605") return f.pipes < 2 ? "주입 관로 차단 · " + std::to_string(f.pipes) + "/2" : "외부 주력 분리기 작동";
    if (quest.id == "C605_RESCUE")
    {
        const char* hints[] = {"결계 담당에게 통로 확인", "동생과 라엔에게 접근해 F로 호송 시작",
            "동생과 라엔을 모두 안전선까지 안내", "의무 담당에게 응급 처치 확인"};
        return hints[(std::min)(3, f.rescue)];
    }
    if (quest.id == "C607")
    {
        if (storyArena != StoryEncounter::FinalCurse) return "중앙 의식장으로 재진입 · F";
        static const char* hints[] = {"십자 바깥", "대각선 사이", "초록 중심 안", "붉은 중심 밖",
            "세 초록 원 중 하나", "붉은 고리 피하기", "귀환문 앞 초록 원"};
        return std::string(f.seals == 7 ? "체력 12%·칠흔 7패턴 · " : "봉인 해제 · ") + FinalPatternName() +
               " / " + hints[(std::max)(0, (std::min)(6, finalPattern))];
    }
    if (quest.id == "C608") return "노출된 핵에 접근해 F · 마지막 합동 공격";
    return quest.objective;
}

const char* FinalSiteText(const std::string& id) const
{
    if (levelOne.finale.remembered && id == "parent")
        return levelOne.finale.family ? "너희 둘이 무사히 돌아와서 정말 다행이야. 언제든 집으로 오렴." :
            "동생의 방과 물건을 기억했단다. 꼭 무사히 함께 돌아와 줘.";
    if (levelOne.finale.remembered && id == "child")
        return "이제 기억나! 너희 둘이 같이 다니던 모습이야.";
    if (levelOne.finale.remembered && id == "merchant")
        return "동생까지 기억났어. 이번에는 둘이 함께 왔으면 좋겠구나.";
    if (levelOne.finale.family && id == "sibling")
        return "형, 이제 걱정하지 마. 나는 내 이름으로 여기서 살아갈 거야.";
    if (levelOne.finale.successorSeen && id == "lab_successor")
        return "나에게도 내가 고른 일과 친구들이 생겼어. 네가 걸어온 길과 달라도 괜찮겠지?";
    if (id == "final_anchor_a") return "처음 함께했던 묘역의 풍경이 겹쳐 있다. 동생과 약속했던 두 줄의 표시가 길을 이어 준다.";
    if (id == "final_anchor_b") return "수도원의 종소리가 지금은 멈추어 있다. 과거가 아닌 실제 길의 연결을 확인했다.";
    if (id == "final_anchor_c") return "죽은 자의 도시에서 회수한 기억의 핵이 반응한다. 최종 전초로 이어지는 길이 열린다.";
    if (id == "final_echo") return "이름 없는 기억들을 남기고 떠나고 싶어. 네가 원한다면 잠시 힘을 보탤 수도 있어.";
    if (id == "raen_final") return "이번에는 나 혼자 희생하는 일은 없을 거야. 둘 모두 살아서 돌아오자.";
    if (id == "final_plan") return "실험실에서 본 두 관로와 분리 장치의 표식이다. 이름 은폐를 풀고 주입을 멈춰야 한다.";
    if (id == "final_ward_plan") return "마자크의 공격이 끊기면 결계 담당과 운반 담당이 구조로를 열겠다.";
    if (id == "final_sibling") return "형… 나, 우리 집으로 돌아가고 싶어. 나 아직 내 이름을 기억해.";
    if (id == "raen_rescued") return "동생이 안전한 걸 확인했어. 나도… 살아서 돌아갈게.";
    if (id == "final_ward") return "외부 주력의 재연결을 막을게. 두 사람을 안전선으로 옮겨 줘.";
    if (id == "final_aid") return "두 사람 모두 자아와 육체가 유지되고 있어. 응급 처치를 완료했어.";
    if (id == "final_transport") return "두 사람을 한 명도 두고 가지 않을 거야. 안전선으로 함께 가자.";
    if (id == "raen_epilogue") return "잃은 기억을 되찾지는 못했지만 괜찮아. 함께 살아온 지금이 내 기억이니까.";
    return nullptr;
}

void FinalAdvance(const char* name, const char* text)
{
    AdvanceChapter();
    Say(name, text);
    dialoguePending = true;
    autoSaveTime = 30;
    ClearInput();
}

bool FinalChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && quest->id == "C601";
}

std::array<const char*, 4> FinalChoiceLabels() const
{
    return {"선택한 봉인권으로 봉인 시도", "자유롭게 해방한다", "도움을 받지 않고 떠난다", "종료하기"};
}

std::string FinalChoiceQuestion() const
{
    if (!levelOne.notice.empty())
        return levelOne.notice + " · 보유 봉인권: " + std::to_string(levelOne.tickets[levelOne.selectedTicket]);
    return "마지막 메아리의 기억을 어떻게 할까요? 봉인 실패 시 재시도하거나 해방할 수 있습니다. 보유 봉인권: " +
           std::to_string(levelOne.tickets[levelOne.selectedTicket]);
}

void ChooseFinal(int choice)
{
    if (!FinalChoiceOpen() || choice < 1 || choice > 4) return;
    if (choice == 1)
    {
        int& ticket = levelOne.tickets[levelOne.selectedTicket];
        if (ticket <= 0)
        {
            levelOne.notice = "선택한 봉인권이 없습니다. 해방하거나 진행해도 됩니다.";
            return;
        }
        --ticket;
        if (levelOne.Roll() > levelOne.captureRules.normalChance)
        {
            levelOne.notice = "봉인 실패. 봉인권 1장을 소모했습니다. 해방 또는 재시도가 가능합니다.";
            return;
        }
        levelOne.collection.push_back({SpiritCatalog::Forgotten, 3, false});
    }
    chapter.choicePending = dialoguePending = false;
    ClearInput();
    if (choice == 4) return;
    levelOne.notice.clear();
    levelOne.finale.echoChoice = choice;
    FinalAdvance("마지막 메아리", choice == 1 ? "메아리의 기억을 봉인했다. 실제 보유 주령으로 함께할 수 있다." :
        choice == 2 ? "메아리가 자유롭게 흩어졌다. 마지막 전장의 안전 구간이 넓어진다." :
                      "메아리를 그대로 두었다. 필수 구조 작전은 달라지지 않는다.");
}

void ResetFinalPattern()
{
    finalPattern = finalPatternMask = 0;
    finalPatternTime = 0;
}

void ResetFinalArenaAttempt(int encounter)
{
    auto& f = levelOne.finale;
    if (encounter == StoryEncounter::NameEater)
        f.nameLinks = 0;
    if (encounter == StoryEncounter::FinalCurse)
    {
        f.seals = f.coreExposed = 0;
        ResetFinalPattern();
        chapter.step = chapter.Index("C607");
        chapter.rewardPending = false;
    }
}

bool InteractFinal()
{
    using namespace StoryLayout;
    const auto* quest = chapter.Current();
    if (controlling || !quest || !IsFinalTask(*quest) || FinalNeedsEntrance(*quest)) return false;
    auto& f = levelOne.finale;
    if (quest->id == "C604" && (storyArena != StoryEncounter::NameEater || f.nameLinks == 7)) return false;
    if (quest->id == "C607" && storyArena != StoryEncounter::FinalCurse)
    {
        if (Distance(player, FinalGate) >= 70.) return false;
        ResetFinalPattern();
        EnterArena(*StoryRoom::ForEncounter(StoryEncounter::FinalCurse), true);
        return true;
    }
    if (quest->id == "C607" && f.seals == 7) return false;
    if (quest->id == "C608" && (storyArena != StoryEncounter::FinalCurse || !f.coreExposed)) return false;
    if (Distance(player, FinalObjectivePosition(*quest)) >= 62.) return false;
    ClearInput();
    if (quest->id == "C600")
    {
        const char* ids[] = {"final_anchor_a", "final_anchor_b", "final_anchor_c"};
        const int i = CityNextBit(f.anchors);
        f.anchors |= 1 << i;
        if (f.anchors == 7) FinalAdvance("최종 전초", FinalSiteText(ids[i]));
        else { Say("기억 고정점", FinalSiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C601")
    {
        levelOne.notice.clear();
        chapter.choicePending = true;
    }
    else if (quest->id == "C602")
    {
        const char* ids[] = {"raen_final", "final_plan", "final_ward_plan"};
        const int i = CityNextBit(f.plan);
        f.plan |= 1 << i;
        if (f.plan == 7) FinalAdvance("구조 순서 확인", FinalSiteText(ids[i]));
        else { Say("작전 확인", FinalSiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C604")
    {
        f.nameLinks |= 1 << CityNextBit(f.nameLinks);
        Say("은폐 연결 차단", f.nameLinks == 7 ? "세 연결이 끊어졌다. 이름을 삼킨 자를 쓰러뜨리자." :
            "기억 매개를 하나 끊었다. " + std::to_string(CityCountBits(f.nameLinks)) + "/3");
    }
    else if (quest->id == "C605")
    {
        ++f.pipes;
        if (f.pipes == 3) StartStoryScene(StoryScene::FinalInjury);
        else Say("주입 차단", "동생에게 주입되는 외부 주력의 연결을 끊었다. " + std::to_string(f.pipes) + "/2");
    }
    else if (quest->id == "C605_RESCUE")
    {
        if (f.rescue == 0)
        {
            f.rescue = 1;
            Say("결계 담당", FinalSiteText("final_ward"));
        }
        else if (f.rescue == 1)
        {
            f.rescue = 2;
            f.sibling = FinalSibling;
            f.raen = FinalWounded;
            finalSiblingWalk = finalRaenWalk = {};
            Say("호송 시작", "두 사람을 안전선까지 안내하자. 플레이어를 따라 이동합니다.");
        }
        else if (f.rescue == 2)
        {
            if (Distance(f.sibling, FinalSafe) > 90. || Distance(f.raen, FinalSafe) > 90.)
            {
                Say("안전선", "동생과 라엔이 모두 도착할 때까지 기다려야 한다.");
                return true;
            }
            f.rescue = 3;
            f.sibling = {FinalSafe.x - 42, FinalSafe.y - 20};
            f.raen = {FinalSafe.x + 42, FinalSafe.y - 20};
            finalSiblingWalk.moving = finalRaenWalk.moving = false;
            Say("호송 완료", "두 사람 모두 도착했다. 마지막으로 응급 처치 상태를 확인하자.");
        }
        else
        {
            f.rescue = 4;
            FinalAdvance("두 사람의 구조 완료", "동생과 라엔 모두 생존했다. 의무 담당이 안전선에서 보호한다. 이제 마자크를 막으러 가자.");
        }
    }
    else if (quest->id == "C606") StartStoryScene(StoryScene::FinalTransformation);
    else if (quest->id == "C607")
    {
        f.seals |= 1 << CityNextBit(f.seals);
        domainShake = (std::max)(domainShake, .12f);
        Say("칠흔 봉인", f.seals == 7 ? "세 봉인을 끊었다. 일곱 흔적에 맞서 핵을 노출시키자." :
            "봉인 연결을 끊었다. " + std::to_string(CityCountBits(f.seals)) + "/3");
    }
    else if (quest->id == "C608") StartStoryScene(StoryScene::FinalStrike);
    else if (quest->id == "E001")
    {
        player = spirit = camera = FinalHome;
        StartStoryScene(StoryScene::FinalHomecoming);
    }
    else if (quest->id == "E002")
    {
        if (!(f.recovery & 1))
        {
            f.recovery = 1;
            Say("동생", "이젠 다시 내 이름으로 살 수 있어. 같이 밥 먹으러 가자.");
            dialoguePending = true;
        }
        else
        {
            f.recovery = 3;
            FinalAdvance("라엔", FinalSiteText("raen_epilogue"));
        }
    }
    else if (quest->id == "E003")
    {
        f.successorSeen = 1;
        FinalAdvance("새 전승자", "네가 걸어온 길을 닮았지만, 나는 이제 내가 고른 길을 갈 거야.");
    }
    else if (quest->id == "E004")
    {
        const int i = CityNextBit(f.letters);
        f.letters |= 1 << i;
        if (f.letters == 7) StartStoryScene(StoryScene::FinalCredits);
        else if (i == 0)
        {
            Say("마을의 편지", levelOne.operation.support & 1 ? "고립되었던 주민이 가족에게 돌아갔다는 소식이다." :
                "의식이 멎자 여러 마을의 길이 원래 모습으로 돌아왔다.");
            dialoguePending = true;
        }
        else
        {
            Say("도시와 사당의 편지", levelOne.city.meal == 2 ? "죽은 자의 도시는 함께 나눈 빵을 기억하고 있다. 사당의 종소리도 조용해졌다." :
                "죽은 자의 도시와 사당에 평온이 돌아왔다. 각자의 삶이 계속된다.");
            dialoguePending = true;
        }
    }
    autoSaveTime = 30;
    return true;
}

bool UpdateFinal(const Chapter::Quest& quest)
{
    if (!IsFinalTask(quest) || quest.id == "C604") return false;
    chapter.rewardPending = false;
    if (quest.id != "C607" || storyArena != StoryEncounter::FinalCurse) return true;
    if (auto* boss = levelOne.ActiveStoryEnemy(StoryEncounter::FinalCurse))
    {
        arenaFocus = boss->position;
        if (levelOne.finale.seals == 7 && boss->health <= boss->maximum * .12f + .01f && finalPatternMask == 127)
        {
            levelOne.finale.coreExposed = 1;
            const auto* room = StoryRoom::ForEncounter(StoryEncounter::FinalCurse);
            levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(), levelOne.projectiles.end(),
                [room](const LevelOne::Projectile& shot) { return StoryRoom::Contains(*room, shot.position, 100); }), levelOne.projectiles.end());
            FinalAdvance("핵 노출", "일곱 흔적의 연결이 끊겼다. 실제 함께한 주령들의 힘과 마지막 공격으로 핵을 파괴하자.");
        }
    }
    return true;
}

bool FinalPatternUnsafe(WorldPoint focus) const
{
    using namespace StoryLayout;
    const double dx = focus.x - FinalRitualCenter.x, dy = focus.y - FinalRitualCenter.y;
    const double d = std::hypot(dx, dy), bonus = FinalSafeBonus();
    switch (finalPattern)
    {
    case 0: return std::abs(dx) < 54. - bonus || std::abs(dy) < 54. - bonus;
    case 1: return std::abs(dx + dy) < 75. - bonus || std::abs(dx - dy) < 75. - bonus;
    case 2: return d > 126. + bonus;
    case 3: return d < 158. - bonus;
    case 4:
        for (const auto& seal : FinalSeals) if (Distance(focus, seal) <= 83. + bonus) return false;
        return true;
    case 5: return d > 82. + bonus && d < 205. - bonus;
    default:
        return Distance(focus, {FinalRitualCenter.x, -1755}) > 125. + bonus;
    }
}

void UpdateFinalCombat(float dt)
{
    const auto* quest = chapter.Current();
    if (!quest || !ControlsActive()) return;
    auto& f = levelOne.finale;
    if (quest->id == "C605_RESCUE" && f.rescue == 2 && World::FinalReserved(player))
    {
        auto follow = [&](WorldPoint& at, SpriteAnimation& animation, double spacing, double speed)
        {
            const WorldPoint old = at;
            const double distance = Distance(at, player);
            if (distance > spacing)
            {
                const double move = (std::min)(distance - spacing, speed * dt);
                LevelOne::Move(at, {(player.x - at.x) * move / distance, (player.y - at.y) * move / distance},
                    [this](WorldPoint p) { return Blocked(p); });
            }
            animation.UpdateWorld(at.x - old.x, at.y - old.y, dt, false, 8.f);
        };
        follow(f.sibling, finalSiblingWalk, 42., 98.);
        follow(f.raen, finalRaenWalk, 66., 92.);
    }
    if (quest->id != "C607" || storyArena != StoryEncounter::FinalCurse) return;
    finalPatternTime += dt;
    if (finalPatternTime < FinalPatternDuration()) return;
    finalPatternTime = 0;
    const WorldPoint focus = controlling ? spirit : player;
    if (FinalPatternUnsafe(focus))
    {
        levelOne.damageSpirit = controlling ? selectedCompanion : -1;
        const float support = float(CityCountBits(levelOne.operation.support));
        levelOne.Hurt((finalPattern == 6 ? 31.f : 21.f) - support * 3.f - (f.echoChoice == 1 ? 2.f : 0.f));
        domainShake = (std::max)(domainShake, .18f);
    }
    finalPatternMask |= 1 << finalPattern;
    finalPattern = (finalPattern + 1) % 7;
    Say("칠흔의 파동", FinalPatternName());
}

void RetryFinalRescue()
{
    auto& f = levelOne.finale;
    f.rescue = (std::min)(f.rescue, 1);
    f.sibling = StoryLayout::FinalSibling;
    f.raen = StoryLayout::FinalWounded;
    finalSiblingWalk = finalRaenWalk = {};
    ResetControls();
    controlling = dialoguePending = false;
    levelOne.health = levelOne.MaximumHealth();
    levelOne.damageSpirit = -1;
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    for (auto& member : levelOne.collection) member.health = 100;
    player = spirit = camera = StoryLayout::FinalWard;
    ClearInput();
    Say("구조 재도전", "두 사람을 다시 호송할 수 있다. 은폐 해제와 주입 차단은 유지되었다.");
}

bool FinalCheckpointAvailable() const
{
    return chapter.step >= chapter.Index("C600") && !chapter.quests.empty();
}

void RetryFinalJourney()
{
    const auto& f = levelOne.finale;
    ResetControls();
    controlling = dialoguePending = false;
    levelOne.health = levelOne.MaximumHealth();
    levelOne.damageSpirit = -1;
    levelOne.orderSeal = {};
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    for (auto& member : levelOne.collection) member.health = 100;
    player = spirit = camera = f.family ? StoryLayout::FinalHome :
        f.rescue == 4 ? StoryLayout::FinalSafe : StoryLayout::OperationCentral;
    ClearInput();
    Say("안전 거점", "지금까지 확정한 스토리와 구조 결과를 유지한 채 다시 시작합니다.");
}
