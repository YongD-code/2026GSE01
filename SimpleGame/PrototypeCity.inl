// Chapter 3: the dead city is a refuge, not a hostile encounter camp.
int cityEchoAnchor = -1;

static int CityCountBits(int bits)
{
    return (bits & 1 ? 1 : 0) + (bits & 2 ? 1 : 0) + (bits & 4 ? 1 : 0);
}

static int CityNextBit(int bits)
{
    for (int i = 0; i < 3; ++i)
        if (!(bits & (1 << i)))
            return i;
    return 2;
}

bool IsCityTask(const Chapter::Quest& quest) const
{
    return quest.trigger == "city_tasks";
}

bool CityBattle() const
{
    const auto* quest = chapter.Current();
    return cityEchoAnchor >= 0 || (quest && quest->id == "C303" && levelOne.city.knightChoice == 2);
}

WorldPoint CityObjectivePosition(const Chapter::Quest& quest) const
{
    const auto& c = levelOne.city;
    if (quest.id == "C300")
        return c.welcome == 0 ? StoryLayout::CityGatekeeper : StoryLayout::CityBaker;
    if (quest.id == "C301")
        return !(c.supplies & 1) ? StoryLayout::CityGrain :
               !(c.supplies & 2) ? StoryLayout::CityOven : StoryLayout::CityBaker;
    if (quest.id == "C302")
        return StoryLayout::CityEvidence[CityNextBit(c.evidence)];
    if (quest.id == "C303")
    {
        if (c.knightChoice == 2)
            for (const auto& enemy : levelOne.enemies)
                if (enemy.boss == StoryEncounter::CityKnight && enemy.health > 0 && !enemy.weakened)
                    return enemy.position;
        return c.knightRelic ? StoryLayout::CityKnight : StoryLayout::CityKnightRelic;
    }
    if (quest.id == "C304")
        return StoryLayout::CityArchive[CityNextBit(c.archive)];
    if (quest.id == "C305")
    {
        if (cityEchoAnchor >= 0)
            for (const auto& enemy : levelOne.enemies)
                if (enemy.boss == StoryEncounter::CityEcho && enemy.health > 0)
                    return enemy.position;
        return StoryLayout::CityAnchors[CityNextBit(c.anchors)];
    }
    return StoryLayout::CityRaen;
}

std::pair<int, int> CityTaskProgress(const Chapter::Quest& quest) const
{
    const auto& c = levelOne.city;
    if (quest.id == "C300") return {c.welcome, 2};
    if (quest.id == "C301") return {CityCountBits(c.supplies) + (c.meal != 0), 3};
    if (quest.id == "C302") return {CityCountBits(c.evidence), 3};
    if (quest.id == "C303") return {c.knightRelic + int(levelOne.resolvedBosses.count(StoryEncounter::CityKnight)), 2};
    if (quest.id == "C304") return {CityCountBits(c.archive), 3};
    if (quest.id == "C305") return {CityCountBits(c.anchors), 3};
    return {0, 1};
}

std::string CityObjectiveText(const Chapter::Quest& quest) const
{
    const auto& c = levelOne.city;
    if (quest.id == "C300") return c.welcome ? "빵 주령이 있는 피난처에서 F" : "피난처 문지기에게 F로 대화";
    if (quest.id == "C301") return !(c.supplies & 1) ? "서쪽 곡물 자루 회수 · F" :
        !(c.supplies & 2) ? "동쪽 화덕 손잡이 회수 · F" : "빵 주령에게 돌아가 식사 또는 보상 선택";
    if (quest.id == "C302")
    {
        const char* hints[] = {"도착 장부의 이송 번호 확인", "객실에서 동생의 손수건 조사", "벽에 남은 둘만의 길 표시 조사"};
        return hints[CityNextBit(c.evidence)];
    }
    if (quest.id == "C303") return c.knightChoice == 2 ? "통곡하는 기사와 결투" :
        c.knightRelic ? "기사에게 휘장을 돌려주고 방식 선택" : "서쪽에 떨어진 기사의 휘장 조사";
    if (quest.id == "C304")
    {
        const char* hints[] = {"백 년 전 참사 기록 조사", "라엔을 닮은 옛 초상 조사", "최근 실험 운송 문서 대조"};
        return hints[CityNextBit(c.archive)];
    }
    if (quest.id == "C305") return cityEchoAnchor >= 0 ? "거짓 기억의 환영을 격파" : "기억 고정점에서 실제 사연 선택 · F";
    return "라엔에게 기억의 핵과 초상에 대해 묻기 · F";
}

const char* CitySiteText(const std::string& id) const
{
    if (id == "city_gatekeeper") return "이 거리는 주령과 피난민이 함께 지내는 곳이야. 적으로 대하지 말게.";
    if (id == "city_baker") return "피란민과 길 잃은 아이들이 먹을 빵을 굽고 있어. 그 아이는 내 빵을 다른 환자들에게 나눠 주었지.";
    if (id == "city_refugee") return "여기서 살아 있는 사람이라고 모두 적대하는 것은 아니야. 빵과 물을 받아 겨우 버텼어.";
    if (id == "city_lantern") return "등불이 꺼지면 길을 잃은 사람들이 이곳을 찾지 못한다. 오늘도 불을 지켜야 해.";
    if (id == "city_grain") return "피난처에 보급할 곡물 자루다.";
    if (id == "city_oven") return "화덕의 부러진 손잡이다. 이 부품으로 화덕을 고칠 수 있다.";
    if (id == "city_arrivals") return "도착 장부: 최근 운송 번호가 성흔회 인계표의 번호와 일치한다. 이송된 아이는 다른 피해자들의 식사를 도왔다.";
    if (id == "city_room") return "둘이 함께 매듭지었던 손수건. 오래된 유물이 아닌 최근 사용한 물건이다.";
    if (id == "city_mark") return "벽의 두 획은 둘만 아는 길 표시다. 동생은 살아서 이 흔적을 남겼다.";
    if (id == "city_insignia") return "손에 쥐면 기사의 이름이 희미하게 드러나는 낡은 휘장이다.";
    if (id == "city_knight") return "내 이름이 새겨진 휘장을 잃어버렸다. 지켜야 할 사람들의 얼굴도 잊고 싶지 않다.";
    if (id == "city_disaster") return "백 년 전 도시 참사의 기록. 그 시기에는 최근 이송 번호가 존재하지 않았다.";
    if (id == "city_portrait") return "참사 이전의 초상화. 지금의 라엔과 같은 얼굴이지만 기록은 백 년 전이다.";
    if (id == "city_manifest") return "최근 실험 문서: 운송 번호 일치. 지시자 마자크. 지하 시설로 인계하라는 명령이 남아 있다.";
    if (id == "raen_city") return chapter.step > chapter.Index("C307") ?
        "이제 내 과거와 동생의 이송 장소를 함께 살펴보자. 나는 그 사람과 다른 삶을 살고 있어." : "기억의 핵을 보여줘.";
    if (id == "city_facility") return chapter.step > chapter.Index("C307") ?
        "기억의 핵으로 시설 입구의 봉인이 풀렸다. 다음 장은 지하 연구실로 이어진다." : "기억의 핵이 반응하는 닫힌 문이다.";
    if (id.compare(0, 12, "city_anchor_") == 0) return "주민의 사연과 일치하는 기억만 거짓 환영을 지울 수 있다.";
    return nullptr;
}

bool CityChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && (quest->id == "C301" || quest->id == "C303" || quest->id == "C305");
}

const char* CityChoiceQuestion() const
{
    const auto* quest = chapter.Current();
    if (!quest) return "";
    if (quest->id == "C301") return "화덕이 다시 따뜻해졌다. 의뢰 보상을 받을까, 함께 빵을 나눌까?";
    if (quest->id == "C303") return "휘장을 돌려받은 기사가 원념에 흔들린다. 어떻게 통로를 열까?";
    static const char* questions[] = {"빵 주령이 빵을 굽던 이유는?", "기사는 어떤 유품을 찾았는가?", "동생이 벽에 남긴 흔적은?"};
    return questions[CityNextBit(levelOne.city.anchors)];
}

std::array<const char*, 4> CityChoiceLabels() const
{
    const auto* quest = chapter.Current();
    if (!quest) return {"", "", "", ""};
    if (quest->id == "C301") return {"1  의뢰 보상 받기", "2  공동 식사 나누기", "", "4  돌아가기"};
    if (quest->id == "C303") return {"1  휘장을 돌려주고 진정시키기", "2  기사와 결투하기", "", "4  돌아가기"};
    const int index = CityNextBit(levelOne.city.anchors);
    if (index == 0) return {"1  실험 지시자를 위해", "2  피란민과 길 잃은 아이들을 위해", "3  포획병을 위해", "4  돌아가기"};
    if (index == 1) return {"1  이름 새긴 기사의 휘장", "2  검은 성유물", "3  운송 상자", "4  돌아가기"};
    return {"1  성흔회 깃발", "2  마자크의 이름", "3  둘만 아는 길 표시", "4  돌아가기"};
}

void CityComplete(const char* speakerName, const char* text)
{
    AdvanceChapter();
    Say(speakerName, text);
    dialoguePending = true;
    autoSaveTime = 30;
    ClearInput();
}

void ChooseCity(int choice)
{
    if (!CityChoiceOpen() || choice < 1 || choice > 4) return;
    const auto* quest = chapter.Current();
    if (choice == 3 && quest->id != "C305") return;
    chapter.choicePending = false;
    dialoguePending = false;
    ClearInput();
    if (choice == 4) return;
    auto& c = levelOne.city;
    if (quest->id == "C301")
    {
        c.meal = choice;
        if (choice == 1)
        {
            levelOne.gold += 35;
            ++levelOne.potions;
        }
        else ++chapter.empathy;
        CityComplete("빵 굽는 주령", choice == 1 ? "고마워. 보상을 받아. 도착 장부도 보여줄게." :
            "같이 먹으니 기쁘구나. 이후에도 피난처의 빵을 나눌게. 도착 장부를 확인해 봐.");
        return;
    }
    if (quest->id == "C303")
    {
        if (choice == 1)
        {
            c.knightChoice = 1;
            ++chapter.empathy;
            levelOne.resolvedBosses.insert(StoryEncounter::CityKnight);
            LevelOne::Enemy remnant{};
            remnant.boss = StoryEncounter::CityKnight;
            remnant.type = SpiritCatalog::Skeleton;
            remnant.position = remnant.home = StoryLayout::CityKnight;
            remnant.health = 1.f;
            remnant.maximum = 260.f;
            remnant.weakened = true;
            remnant.remnantTime = 60.f;
            remnant.remnantRarity = 3;
            remnant.trail.push_back(remnant.position);
            levelOne.enemies.push_back(std::move(remnant));
            CityComplete("통곡하는 기사", "내 이름이 돌아왔다. 기록관으로 가도 좋다. 원한다면 내 잔영을 봉인해 다오.");
        }
        else
        {
            SaveProgress(false);
            player = {StoryLayout::CityKnight.x, StoryLayout::CityKnight.y + 85};
            spirit = {player.x + 35, player.y};
            camera = player;
            levelOne.EnsureBoss(StoryEncounter::CityKnight, StoryLayout::CityKnight,
                                player, [this](WorldPoint p) { return Blocked(p); });
            if (auto* enemy = levelOne.ActiveStoryEnemy(StoryEncounter::CityKnight))
            {
                c.knightChoice = 2;
                enemy->alerted = true;
                levelOne.arenaBoss = StoryEncounter::CityKnight;
                Say("기사를 제압하라", "휘장의 기억을 되찾을 때까지 결투한다. 사망 시 R로 재도전 가능.");
            }
            else Say("기사의 길", "결투 공간을 확보하지 못했습니다. 다시 시도하세요.");
        }
        return;
    }
    const int index = CityNextBit(c.anchors);
    const int answers[] = {2, 1, 3};
    if (choice == answers[index])
    {
        c.anchors |= 1 << index;
        if (c.anchors == 7)
            CityComplete("기억의 거리", "세 고정점이 깨졌다. 거울 회랑의 문이 드러났다.");
        else
        {
            Say("진짜 기억", "증언과 일치하는 기억이다. 다음 고정점을 조사하자.");
            autoSaveTime = 30;
        }
    }
    else
    {
        SaveProgress(false);
        static constexpr WorldPoint echoes[] = {{2170, -1145}, {2280, -1085}, {2350, -1165}};
        levelOne.resolvedBosses.erase(StoryEncounter::CityEcho);
        levelOne.EnsureBoss(StoryEncounter::CityEcho, echoes[index], player,
                            [this](WorldPoint p) { return Blocked(p); });
        if (auto* enemy = levelOne.ActiveStoryEnemy(StoryEncounter::CityEcho))
        {
            cityEchoAnchor = index;
            enemy->alerted = true;
            levelOne.arenaBoss = StoryEncounter::CityEcho;
            Say("거짓 기억", "환영이 덮쳐 온다. 격파한 뒤 실제 증언을 다시 확인하자.");
        }
        else Say("거짓 기억", "환영을 불러내지 못했습니다. 다시 조사하세요.");
    }
}

bool InteractCity()
{
    const auto* quest = chapter.Current();
    if (!quest || !IsCityTask(*quest) || controlling || CityBattle() ||
        Distance(player, CityObjectivePosition(*quest)) >= 62.) return false;
    auto& c = levelOne.city;
    ClearInput();
    if (quest->id == "C300")
    {
        ++c.welcome;
        if (c.welcome == 2) CityComplete("빵 굽는 주령", "피란민과 아이들을 위해 빵을 굽고 있어. 곡물과 화덕 부품을 찾아줘.");
        else { Say("피난처 문지기", CitySiteText("city_gatekeeper")); dialoguePending = true; }
    }
    else if (quest->id == "C301")
    {
        if (!(c.supplies & 1)) { c.supplies |= 1; Say("회수 완료", "피난처용 곡물 자루를 회수했다."); }
        else if (!(c.supplies & 2)) { c.supplies |= 2; Say("회수 완료", "부서진 화덕 손잡이를 찾았다."); }
        else chapter.choicePending = true;
    }
    else if (quest->id == "C302")
    {
        const int i = CityNextBit(c.evidence);
        const char* ids[] = {"city_arrivals", "city_room", "city_mark"};
        c.evidence |= 1 << i;
        if (c.evidence == 7) CityComplete("생존의 증거", "동생은 살아서 이곳에서 피해자들을 돌봤다. 길 표시는 다음 시설로 이어진다.");
        else { Say("생존 단서", CitySiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C303")
    {
        if (!c.knightRelic) { c.knightRelic = 1; Say("기사의 휘장", CitySiteText("city_insignia")); dialoguePending = true; }
        else chapter.choicePending = true;
    }
    else if (quest->id == "C304")
    {
        const int i = CityNextBit(c.archive);
        const char* ids[] = {"city_disaster", "city_portrait", "city_manifest"};
        c.archive |= 1 << i;
        if (c.archive == 7) CityComplete("지시자 · 마자크", CitySiteText(ids[i]));
        else { Say("기록관", CitySiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C305") chapter.choicePending = true;
    else if (quest->id == "C307") StartStoryScene(StoryScene::CityConfession);
    autoSaveTime = 30;
    return true;
}

bool UpdateCity(const Chapter::Quest& quest)
{
    if (!IsCityTask(quest)) return false;
    chapter.rewardPending = false;
    if (quest.id == "C303" && levelOne.city.knightChoice == 2 &&
        levelOne.resolvedBosses.count(StoryEncounter::CityKnight))
    {
        levelOne.arenaBoss = 0;
        CityComplete("통곡하는 기사", "원념이 잠잠해졌다. 기록관으로 향하자. 남은 잔영의 포획은 선택이다.");
    }
    if (quest.id == "C305" && cityEchoAnchor >= 0 && levelOne.resolvedBosses.count(StoryEncounter::CityEcho))
    {
        levelOne.resolvedBosses.erase(StoryEncounter::CityEcho);
        cityEchoAnchor = -1;
        levelOne.arenaBoss = 0;
        Say("기억의 거리", "환영이 사라졌다. 이전 증언을 다시 확인하고 고정점에 F를 누르자.");
        autoSaveTime = 30;
    }
    return true;
}

void RetryCity()
{
    if (!CityBattle()) return;
    const auto* quest = chapter.Current();
    const bool knight = quest && quest->id == "C303";
    const int id = knight ? StoryEncounter::CityKnight : StoryEncounter::CityEcho;
    const bool knightWon = knight && levelOne.resolvedBosses.count(id);
    if (!knightWon)
        levelOne.enemies.erase(std::remove_if(levelOne.enemies.begin(), levelOne.enemies.end(),
            [id](const LevelOne::Enemy& enemy) { return enemy.boss == id; }), levelOne.enemies.end());
    levelOne.projectiles.erase(std::remove_if(levelOne.projectiles.begin(), levelOne.projectiles.end(),
        [](const LevelOne::Projectile& shot) { return World::CityReserved(shot.position, 100); }), levelOne.projectiles.end());
    levelOne.resolvedBosses.erase(StoryEncounter::CityEcho);
    if (knight && !knightWon) levelOne.city.knightChoice = 0;
    cityEchoAnchor = -1;
    levelOne.arenaBoss = 0;
    ResetControls();
    levelOne.health = levelOne.MaximumHealth();
    levelOne.invulnerability = levelOne.hurtTime = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    levelOne.damageSpirit = -1;
    for (auto& member : levelOne.collection) member.health = 100;
    controlling = chapter.choicePending = dialoguePending = false;
    player = spirit = camera = knight ? StoryLayout::CityKnight : StoryLayout::CityAnchors[CityNextBit(levelOne.city.anchors)];
    ClearInput();
    if (knightWon) UpdateCity(*quest);
    else Say("피난처 재정비", "확인했던 단서는 유지됩니다. F로 다시 선택하세요.");
}
