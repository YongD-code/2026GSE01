// Chapter 4: objective-driven laboratory rescue and scripted return.
float labDefenseTime = 0.f;
SpriteAnimation labEscortAnimation;
static constexpr float LabDefenseDuration = 7.f;

bool IsLabChapter(const Chapter::Quest& quest) const
{
    return quest.id.size() >= 2 && quest.id[0] == 'C' && quest.id[1] == '4';
}

bool IsLabTask(const Chapter::Quest& quest) const
{
    return quest.trigger == "lab_tasks";
}

bool LabNeedsEntrance(const Chapter::Quest& quest) const
{
    return IsLabChapter(quest) && !World::LabReserved(player) && !StoryRoom::At(player);
}

WorldPoint LabObjectivePosition(const Chapter::Quest& quest) const
{
    const auto& l = levelOne.lab;
    if (LabNeedsEntrance(quest))
        return StoryLayout::CityFacility;
    if (quest.id == "C400") return !(l.access & 1) ? StoryLayout::LabAccess : StoryLayout::LabOldRecord;
    if (quest.id == "C401") return l.research != 7 ? StoryLayout::LabResearch[CityNextBit(l.research)] : StoryLayout::LabRaen;
    if (quest.id == "C402_RESCUE")
    {
        const WorldPoint points[] = {StoryLayout::LabPipes[0], StoryLayout::LabPipes[1],
                                     StoryLayout::LabSeparator, StoryLayout::LabVictim, StoryLayout::LabSurvivor};
        return points[(std::min)(4, l.rescue)];
    }
    if (quest.id == "C402_RETURN") return !(l.returnStudy & 1) ? StoryLayout::LabReturnDevice : StoryLayout::LabReturnRecord;
    if (quest.id == "C403") return StoryLayout::LabMemory;
    if (quest.id == "C403_ROUTE")
    {
        const WorldPoint points[] = {StoryLayout::LabSurvivor, StoryLayout::LabManifest, StoryLayout::LabPlan};
        return points[CityNextBit(l.route)];
    }
    if (quest.id == "C404")
    {
        if (storyArena != StoryEncounter::MemoryKing) return StoryLayout::LabPowerGate;
        if (!(l.powerSeals & 1)) return StoryLayout::LabPowerSeals[0];
        if (!(l.powerSeals & 2)) return StoryLayout::LabPowerSeals[1];
        for (const auto& enemy : levelOne.enemies)
            if (enemy.boss == StoryEncounter::MemoryKing && enemy.health > 0) return enemy.position;
        return StoryLayout::LabCore;
    }
    if (quest.id == "C405") return l.evacuated ? StoryLayout::LabCore : StoryLayout::LabEvacuation;
    if (quest.id == "C406") return StoryLayout::LabReturnDevice;
    if (quest.id == "C407")
    {
        const WorldPoint points[] = {StoryLayout::LabSurvivor, StoryLayout::LabReturnRaen, StoryLayout::LabSuccessor};
        return points[CityNextBit(l.aftermath)];
    }
    return quest.destination;
}

std::pair<int, int> LabTaskProgress(const Chapter::Quest& quest) const
{
    const auto& l = levelOne.lab;
    if (quest.id == "C400") return {CityCountBits(l.access), 2};
    if (quest.id == "C401") return {CityCountBits(l.research) + (l.raenAnswer != 0), 4};
    if (quest.id == "C402_RESCUE") return {l.rescue, 5};
    if (quest.id == "C402_RETURN") return {CityCountBits(l.returnStudy), 2};
    if (quest.id == "C403") return {l.memoryChoice != 0, 1};
    if (quest.id == "C403_ROUTE") return {CityCountBits(l.route), 3};
    if (quest.id == "C404") return {CityCountBits(l.powerSeals), 3};
    if (quest.id == "C405") return {l.evacuated + l.coreDestroyed, 2};
    if (quest.id == "C406") return {l.returned, 1};
    return {CityCountBits(l.aftermath), 3};
}

std::string LabObjectiveText(const Chapter::Quest& quest) const
{
    const auto& l = levelOne.lab;
    if (LabNeedsEntrance(quest)) return "도시 북쪽 지하 시설 입구에서 F로 진입";
    if (quest.id == "C400") return !(l.access & 1) ? "기억의 핵으로 출입 장치 작동 · F" : "본래의 연구 기록 조사 · F";
    if (quest.id == "C401")
    {
        const char* hints[] = {"라엔의 생성 기록 조사", "인공 육체 도면 조사", "마자크 점거 후 기록 조사"};
        return l.research == 7 ? "라엔에게 세 기록을 보여주고 대답하기" : hints[CityNextBit(l.research)];
    }
    if (quest.id == "C402_RESCUE")
    {
        const char* hints[] = {"서쪽 주입 관로 차단 · 0/2", "동쪽 주입 관로 차단 · 1/2",
                               "외부 주력 분리기를 작동시키기", "변이 중인 피해자에게 다가가 보호", "피해자와 함께 대피실까지 이동"};
        return hints[(std::min)(4, l.rescue)];
    }
    if (quest.id == "C402_RETURN") return !(l.returnStudy & 1) ? "자아 귀환 장치 조사" : "시험 기록과 조건 확인 후 잔광 복구 관찰";
    if (quest.id == "C403") return "옛 기억 조각을 조사해 보존 또는 반환";
    if (quest.id == "C403_ROUTE")
    {
        const char* hints[] = {"구출한 피해자의 증언 듣기", "최종 인계 기록 대조", "칠흔 도면 회수"};
        return hints[CityNextBit(l.route)];
    }
    if (quest.id == "C404") return storyArena != StoryEncounter::MemoryKing ? "동력실 결계문에서 F" :
        !(l.powerSeals & 1) ? "서쪽 동력 봉쇄 장치 파괴 · F" :
        !(l.powerSeals & 2) ? "동쪽 동력 봉쇄 장치 파괴 · F" : "기억을 먹는 왕의 체력을 20%까지 낮추기";
    if (quest.id == "C405") return l.evacuated ? "드러난 동력 핵에 접근해 F로 파괴" : "대피 결계를 지켜라 · " +
        std::to_string(int(labDefenseTime)) + " / " + std::to_string(int(LabDefenseDuration)) + "초";
    if (quest.id == "C406") return "귀환 의식";
    if (quest.id == "C407")
    {
        const char* hints[] = {"대피한 피해자의 상태 확인", "라엔이 잃어버린 과거 기억 확인", "새 전승자에게 대화"};
        return hints[CityNextBit(l.aftermath)];
    }
    return quest.objective;
}

const char* LabSiteText(const std::string& id) const
{
    if (id == "lab_exit") return "도시 입구로 이어지는 귀환 장치다.";
    if (id == "lab_access") return "기억의 핵과 맞는 출입 문양이 밝아졌다.";
    if (id == "lab_old_record") return "본래 이 연구는 남은 삶의 흔적을 빈 육체에 정착시키기 위한 것이었다.";
    if (id == "lab_creation") return "라엔의 생성 기록: 백 년 전의 기억을 새로운 육체에 정착시켰다. 기억을 이어받은 새 존재였다.";
    if (id == "lab_body_plan") return "인공 육체는 기억의 저장을 돕는 틀이다. 기억을 복제한다고 동일한 사람이 되지는 않는다.";
    if (id == "lab_occupation") return "최근 점거 기록: 마자크가 시설을 강제로 빼앗아 인간을 주령으로 변이시키는 실험에 이용했다.";
    if (id == "raen_lab") return "내가 가지고 있는 옛 기억은 나의 일부지만, 지금 함께 걸어온 삶도 나의 것이야.";
    if (id == "lab_pipe_a" || id == "lab_pipe_b") return "살아 있는 피해자에게 외부 주력을 강제 주입하는 관로다. 연결을 끊어야 한다.";
    if (id == "lab_separator") return "두 관로를 멈추면 몸에 남은 외부 주력을 분리할 수 있다.";
    if (id == "lab_victim") return "아직… 내 이름이 기억나요. 제발 이 힘을 떼어 주세요.";
    if (id == "lab_survivor") return "두 관로가 끊기고 외부의 힘이 사라지자 내 모습을 되찾았어요. 그 아이는 마지막 의식장으로 끌려갔어요.";
    if (id == "lab_return_device") return "자아의 잔광과 복구 가능한 원래 육체를 맞물리게 하는 장치다.";
    if (id == "lab_return_record") return "귀환에는 아직 남아 있는 자아, 복구 가능한 몸, 정상 작동 장치가 모두 필요하다. 오래전에 죽은 사람은 되살릴 수 없다.";
    if (id == "lab_memory") return "분리된 기억은 라엔이 계승한 옛 기억 일부다. 현재의 라엔의 핵과는 다르다.";
    if (id == "lab_manifest") return "동생의 이송 번호가 최종 인계 기록과 일치한다. 목적지는 칠흔 의식장이다.";
    if (id == "lab_seven_plan") return "일곱 감정이 중앙 의식장의 주력으로 이어진다. 정확한 해독에는 성흔회의 기록이 필요하다.";
    if (id == "lab_power_a" || id == "lab_power_b") return "왕을 지탱하고 대피 통로를 막는 동력 결계다.";
    if (id == "lab_evacuation") return "피해자들이 통로를 지날 시간을 확보해야 한다.";
    if (id == "lab_core") return "대피가 먼저 완료되어야 동력 핵을 안전하게 파괴할 수 있다.";
    if (id == "raen_return") return levelOne.lab.raenCost ? "옛 노래가 떠오르지 않아. 하지만 너와 여행한 기억은 그대로야." : "귀환 장치를 작동시킬게.";
    if (id == "lab_successor") return "처음 만나는 거죠? 이상하게 손을 이렇게 쥐는 습관이 있어요. 그래도 저는 제 이름을 찾고 싶어요.";
    return nullptr;
}

bool LabChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && (quest->id == "C401" || quest->id == "C403");
}

std::string LabChoiceQuestion() const
{
    const auto* quest = chapter.Current();
    if (quest && quest->id == "C401")
        return "라엔: 내가 가진 기억은 그 사람의 것이야. 그렇다면 나는 누구일까?";
    return "옛 기억 조각을 보존하거나 라엔에게 돌려주자. 인연의 봉인권 " + std::to_string(levelOne.tickets[3]) + "장 보유.";
}

std::array<const char*, 4> LabChoiceLabels() const
{
    const auto* quest = chapter.Current();
    if (quest && quest->id == "C401")
        return {"1  같은 사람일지도 몰라", "2  지금의 너는 다른 사람이다", "3  네가 스스로 정해야 해", "4  돌아가기"};
    return {"1  인연의 봉인권으로 보존", "2  라엔에게 반환", "", "4  돌아가기"};
}

void LabAdvance(const char* name, const char* text)
{
    AdvanceChapter();
    Say(name, text);
    dialoguePending = true;
    autoSaveTime = 30;
    ClearInput();
}

void ChooseLab(int choice)
{
    if (!LabChoiceOpen() || choice < 1 || choice > 4) return;
    const auto* quest = chapter.Current();
    auto& l = levelOne.lab;
    if (quest->id == "C403" && (choice == 3 || (choice == 1 && levelOne.tickets[3] <= 0))) return;
    chapter.choicePending = dialoguePending = false;
    ClearInput();
    if (choice == 4) return;
    if (quest->id == "C401")
    {
        l.raenAnswer = choice;
        if (choice == 3) ++chapter.empathy;
        LabAdvance("라엔", "어떤 대답이든 내 선택은 달라지지 않아. 변이 중인 피해자를 구하러 가자.");
    }
    else
    {
        l.memoryChoice = choice;
        if (choice == 1) --levelOne.tickets[3];
        LabAdvance("옛 기억", choice == 1 ? "인연의 봉인권에 옛 기억 조각을 보존했다. 조종 주령이 아닌 기록이다." :
                   "옛 기억 조각을 라엔에게 돌려주었다. 이제 생존자의 증언을 듣자.");
    }
}

bool InteractLab()
{
    if (controlling || chapter.step < chapter.Index("C400")) return false;
    if (Distance(player, StoryLayout::CityFacility) < 65)
    {
        player = spirit = camera = StoryLayout::LabEntry;
        ClearInput();
        Say("지하 연구시설", "기억의 핵으로 열린 지하 시설이다.");
        return true;
    }
    if (Distance(player, StoryLayout::LabEntry) < 55)
    {
        player = spirit = camera = StoryLayout::CityFacility;
        ClearInput();
        autoSaveTime = 30;
        return true;
    }
    const auto* quest = chapter.Current();
    if (!quest || !IsLabTask(*quest) || LabNeedsEntrance(*quest)) return false;
    auto& l = levelOne.lab;
    if (quest->id == "C404" && (storyArena != StoryEncounter::MemoryKing || l.powerSeals == 3)) return false;
    if (quest->id == "C405" && (storyArena != StoryEncounter::MemoryKing || !l.evacuated)) return false;
    if (quest->id == "C406" || Distance(player, LabObjectivePosition(*quest)) >= 62.) return false;
    ClearInput();
    if (quest->id == "C400")
    {
        if (!(l.access & 1)) { l.access |= 1; Say("출입 장치", LabSiteText("lab_access")); }
        else { l.access |= 2; LabAdvance("연구 기록", LabSiteText("lab_old_record")); }
    }
    else if (quest->id == "C401")
    {
        if (l.research == 7) chapter.choicePending = true;
        else
        {
            const int index = CityNextBit(l.research);
            const char* ids[] = {"lab_creation", "lab_body_plan", "lab_occupation"};
            l.research |= 1 << index;
            Say("연구 기록", LabSiteText(ids[index]));
            dialoguePending = true;
        }
    }
    else if (quest->id == "C402_RESCUE")
    {
        if (l.rescue == 4 && Distance(l.escort, StoryLayout::LabSurvivor) > 90.)
        {
            Say("대피실", "피해자가 도착할 때까지 기다리세요.");
            return true;
        }
        ++l.rescue;
        if (l.rescue <= 2) Say("주입 중단", "주입 관로의 연결을 끊었다. " + std::to_string(l.rescue) + " / 2");
        else if (l.rescue == 3) Say("외부 주력 분리", "몸에 들어가 있던 외부 주력을 떼어냈다.");
        else if (l.rescue == 4)
        {
            l.escort = StoryLayout::LabVictim;
            labEscortAnimation = {};
            Say("피해자 보호", "피해자가 본래 모습으로 돌아왔다. 앞으로 이동하면 따라온다. 대피실까지 함께 가자.");
        }
        else
        {
            l.escort = StoryLayout::LabSurvivor;
            labEscortAnimation.moving = false;
            LabAdvance("피해자 구조", "안전한 대피실에 도착했다. 기억 해제만으로 몸이 회복된 것은 아니다.");
        }
    }
    else if (quest->id == "C402_RETURN")
    {
        if (!(l.returnStudy & 1)) { l.returnStudy |= 1; Say("귀환 장치", LabSiteText("lab_return_device")); }
        else { l.returnStudy |= 2; StartStoryScene(StoryScene::LabReturnStudy); }
    }
    else if (quest->id == "C403") chapter.choicePending = true;
    else if (quest->id == "C403_ROUTE")
    {
        const int index = CityNextBit(l.route);
        const char* ids[] = {"lab_survivor", "lab_manifest", "lab_seven_plan"};
        l.route |= 1 << index;
        if (l.route == 7) LabAdvance("칠흔의 도면", "동생이 마지막 의식장으로 이송되었다. 다른 피해자들의 탈출을 위해 동력실로 가자.");
        else { Say("이송 단서", LabSiteText(ids[index])); dialoguePending = true; }
    }
    else if (quest->id == "C404")
    {
        l.powerSeals |= !(l.powerSeals & 1) ? 1 : 2;
        Say("봉쇄 장치", l.powerSeals == 3 ? "두 장치가 끊어졌다. 왕을 약화해 동력 핵을 드러내자." : "서쪽 장치가 끊어졌다.");
        domainShake = (std::max)(domainShake, .15f);
    }
    else if (quest->id == "C405")
    {
        auto* king = levelOne.ActiveStoryEnemy(StoryEncounter::MemoryKing);
        if (!king) return false;
        l.coreDestroyed = l.officialDeath = 1;
        // Victory and evacuation are irrevocably recorded before the scripted sacrifice.
        levelOne.Resolve(*king, false);
        levelOne.health = (std::max)(1.f, levelOne.health);
        controlling = false;
        levelOne.damageSpirit = -1;
        storyArena = levelOne.arenaBoss = 0;
        if (const auto* room = StoryRoom::ForEncounter(StoryEncounter::MemoryKing))
            levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(), levelOne.projectiles.end(),
                [room](const LevelOne::Projectile& shot) { return StoryRoom::Contains(*room, shot.position, 100); }), levelOne.projectiles.end());
        AdvanceChapter();
        StartStoryScene(StoryScene::LabDeath);
    }
    else if (quest->id == "C407")
    {
        const int index = CityNextBit(l.aftermath);
        const char* ids[] = {"lab_survivor", "raen_return", "lab_successor"};
        l.aftermath |= 1 << index;
        if (l.aftermath == 7) StartStoryScene(StoryScene::LabDeparture);
        else { Say(index == 0 ? "구출된 피해자" : "라엔", LabSiteText(ids[index])); dialoguePending = true; }
    }
    autoSaveTime = 30;
    return true;
}

bool UpdateLab(const Chapter::Quest& quest)
{
    if (!IsLabTask(quest)) return false;
    if (quest.id == "C404")
    {
        if (storyArena != StoryEncounter::MemoryKing) return false;
        chapter.rewardPending = false;
        if (const auto* enemy = levelOne.ActiveStoryEnemy(StoryEncounter::MemoryKing))
        {
            arenaFocus = enemy->position;
            if (levelOne.lab.powerSeals == 3 && enemy->health <= enemy->maximum * .2f + .01f)
            {
                AdvanceChapter();
                labDefenseTime = 0;
                Say("동력 핵 노출", "먼저 대피 결계 주변을 지켜라. 피난 행렬이 지나갈 시간을 확보해야 한다.");
                chapter.rewardPending = false;
            }
        }
        return true;
    }
    chapter.rewardPending = false;
    return true;
}

void UpdateLabDefense(float dt)
{
    const auto* quest = chapter.Current();
    if (quest && quest->id == "C402_RESCUE" && levelOne.lab.rescue == 4 && ControlsActive() &&
        World::LabReserved(player))
    {
        auto& escort = levelOne.lab.escort;
        const WorldPoint previous = escort;
        const double distance = Distance(escort, player);
        if (distance > 48.)
        {
            const double move = (std::min)(distance - 48., 92. * dt);
            LevelOne::Move(escort, {(player.x - escort.x) * move / distance, (player.y - escort.y) * move / distance},
                           [this](WorldPoint p) { return Blocked(p); });
        }
        labEscortAnimation.UpdateWorld(escort.x - previous.x, escort.y - previous.y, dt, false, 8.f);
    }
    if (!quest || quest->id != "C405" || storyArena != StoryEncounter::MemoryKing ||
        levelOne.lab.evacuated || !ControlsActive()) return;
    const WorldPoint focus = controlling ? spirit : player;
    if (Distance(focus, StoryLayout::LabEvacuation) <= 76.)
        labDefenseTime = (std::min)(LabDefenseDuration, labDefenseTime + dt);
    if (labDefenseTime >= LabDefenseDuration)
    {
        levelOne.lab.evacuated = 1;
        Say("대피 완료", "피해자들이 모두 빠져나갔다. 이제 노출된 동력 핵을 파괴하자.");
    }
}

void ResetPowerAttempt()
{
    auto& l = levelOne.lab;
    l.powerSeals = l.evacuated = l.coreDestroyed = 0;
    labDefenseTime = 0;
    chapter.step = chapter.Index("C404");
    chapter.rewardPending = false;
}
