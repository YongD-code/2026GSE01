// Chapter 5: three relays, optional rescue support and the central passage.
bool operationDefenseActive = false;
float operationPulseTime = 0.f;
static constexpr float OperationPulseDuration = 3.2f;

bool IsOperationChapter(const Chapter::Quest& quest) const
{
    return quest.id.size() >= 2 && quest.id[0] == 'C' && quest.id[1] == '5';
}

bool IsOperationTask(const Chapter::Quest& quest) const
{
    return quest.trigger == "operation_tasks";
}

bool OperationNeedsEntrance(const Chapter::Quest& quest) const
{
    return IsOperationChapter(quest) && !World::OperationReserved(player) && !StoryRoom::At(player);
}

WorldPoint OperationObjectivePosition(const Chapter::Quest& quest) const
{
    using namespace StoryLayout;
    const auto& o = levelOne.operation;
    if (OperationNeedsEntrance(quest))
        return OperationGate;
    if (quest.id == "C500")
        return OperationReports[CityNextBit(o.reports)];
    if (quest.id == "C501")
        return OperationClinic[(o.clinic & 1) ? 1 : 0];
    if (quest.id == "C502")
        return OperationDiagram[CityNextBit(o.diagram)];
    if (quest.id == "C503_SEVER")
        return OperationPipes[(std::min)(2, o.separated)];
    if (quest.id == "C503_DEFEND")
        return OperationDefense;
    if (quest.id == "C503_SUPPORT")
        return OperationSupportReport;
    if (quest.id == "C505")
        return o.evidence == 3 ? OperationResponse : OperationEvidence[(o.evidence & 1) ? 1 : 0];
    if (quest.id == "C506")
        return OperationAssembly[CityNextBit(o.assembly)];
    if (quest.id == "C507")
        return OperationFinalGate;
    return quest.destination;
}

std::pair<int, int> OperationTaskProgress(const Chapter::Quest& quest) const
{
    const auto& o = levelOne.operation;
    if (quest.id == "C500") return {CityCountBits(o.reports), 3};
    if (quest.id == "C501") return {CityCountBits(o.clinic), 2};
    if (quest.id == "C502") return {CityCountBits(o.diagram), 3};
    if (quest.id == "C503_SEVER") return {o.separated, 3};
    if (quest.id == "C503_DEFEND") return {o.defended, 3};
    if (quest.id == "C503_SUPPORT") return {CityCountBits(o.support), 2};
    if (quest.id == "C505") return {CityCountBits(o.evidence) + (o.response != 0), 3};
    if (quest.id == "C506") return {CityCountBits(o.assembly), 3};
    return {o.opened, 1};
}

std::string OperationObjectiveText(const Chapter::Quest& quest) const
{
    const auto& o = levelOne.operation;
    if (OperationNeedsEntrance(quest)) return "도시 북동쪽 성흔회 통로에서 F로 진입";
    if (quest.id == "C503_SEVER")
        return o.separated < 2 ? "주입 매개관 차단 · " + std::to_string(o.separated) + "/2" : "분리기를 작동해 중계 차단";
    if (quest.id == "C503_DEFEND")
    {
        if (!operationDefenseActive) return "역류 결계에 접근해 F로 방어 시작";
        return std::string(o.defended % 2 == 0 ? "바깥 안전띠(55~112)로 이동" : "결계 중심(45 이내)으로 이동") +
               " · " + std::to_string(o.defended) + "/3";
    }
    if (quest.id == "C503_SUPPORT") return "서쪽 주민·잔류 장치 지원(선택) 또는 지원 기록에서 계속 · F";
    if (quest.id == "C505" && o.evidence == 3) return "잔류 통신에 응답하기 · F";
    if (quest.id == "C507") return "중앙 통로 장치에서 준비 확인 · F";
    return quest.objective;
}

const char* OperationSiteText(const std::string& id) const
{
    if (id == "op_messenger") return "일곱 마을에서 종소리와 겹쳐진 거리의 소식이 왔다. 모든 곳을 직접 돌 필요는 없어.";
    if (id == "op_letters") return "벨른과 외곽 마을의 편지에는 길이 서로 겹쳐 보이고 주민이 고립됐다는 내용이 적혀 있다.";
    if (id == "op_anomaly") return "여러 지역의 주력 신호가 한 장치에 모이고 있다. 칠흔의 중계 흐름이다.";
    if (id == "op_medic") return "구한 피해자의 기록을 확인했어. 자아와 육체가 남아 있다면 우리도 구조를 도울게.";
    if (id == "op_clinic_record") return "도면과 구조 기록의 표식이 일치한다. 구조대와 함께 움직일 수 있다.";
    if (id == "op_diagram_a") return "전쟁과 배신: 공격 책임자가 첫 관문을 지킨다.";
    if (id == "op_diagram_b") return "기아와 질병: 두 주입 매개체를 분리하면 흐름을 끊을 수 있다.";
    if (id == "op_diagram_c") return "신앙, 사랑, 죽음: 마지막 관문은 역류를 먼저 견뎌야 한다. 중앙에 쌓인 주력은 따로 남는다.";
    if (id == "op_support_person") return "길이 겹치면서 돌아갈 수 없었어. 구조대에게 안내해 줘서 고마워.";
    if (id == "op_support_relay") return "아직 남은 주력을 정리했다. 중앙의 일부 부담을 덜 수 있다.";
    if (id == "op_evidence_a") return "동생은 여러 주령의 주력을 받아들이는 체질이었다. 마자크는 이를 확인한 뒤 납치했다.";
    if (id == "op_evidence_b") return "이름을 삼킨 자를 거쳐 피해자의 기억 연결을 가린다. 정신 공격에 면역인 두 사람만 동생을 기억했다.";
    if (id == "op_transport") return "동생의 몸을 안전하게 옮길 준비가 됐어.";
    if (id == "op_ward") return "통로를 지키고 외부 주력의 재연결을 막겠다.";
    if (id == "op_aid") return "귀환 장치의 조건을 확인하고 구조 직후 응급 처치를 맡을게.";
    if (id == "op_gar") return "네가 먼저 나를 믿어 주었으니 이번에는 내가 너를 엄호하겠다.";
    if (id == "op_baker") return "함께 나눈 빵을 기억해. 구조대에 식량을 가져왔어.";
    if (id == "op_survivor") return "네가 나를 되돌려 주었잖아. 동생도 안전하게 데려올 수 있도록 돕겠어.";
    if (id == "op_sibling_mark") return "아직 살아 있다. 둘만이 알고 있는 표시가 희미하게 남았다.";
    return nullptr;
}

void OperationAdvance(const char* name, const char* text)
{
    AdvanceChapter();
    Say(name, text);
    dialoguePending = true;
    autoSaveTime = 30;
    ClearInput();
}

bool OperationChoiceOpen() const
{
    const auto* quest = chapter.Current();
    return chapter.choicePending && quest && (quest->id == "C505" || quest->id == "C507");
}

std::array<const char*, 4> OperationChoiceLabels() const
{
    if (chapter.Current() && chapter.Current()->id == "C507")
        return {"중앙으로 출발", "정비하고 나중에 출발", "", ""};
    return {"분노를 드러낸다", "반드시 동생을 구하겠다고 선언한다", "아무 말도 하지 않는다", "종료하기"};
}

const char* OperationChoiceQuestion() const
{
    if (chapter.Current() && chapter.Current()->id == "C507")
        return "중앙 통로를 열까요? 저장과 장비 정비를 권합니다. 진입 후에도 귀환문을 사용할 수 있습니다.";
    return "마자크: 그 아이는 내 실험의 가장 아름다운 결과야. 이제 어떻게 할 거지?";
}

void ChooseOperation(int choice)
{
    if (!OperationChoiceOpen() || choice < 1 || choice > 4) return;
    const auto* quest = chapter.Current();
    if (quest->id == "C507")
    {
        if (choice > 2) return;
        chapter.choicePending = dialoguePending = false;
        ClearInput();
        if (choice == 1)
        {
            SaveProgress(false);
            StartStoryScene(StoryScene::OperationDeparture);
        }
        return;
    }
    chapter.choicePending = dialoguePending = false;
    ClearInput();
    if (choice == 4) return;
    levelOne.operation.response = choice;
    const char* replies[] = {"네가 무슨 짓을 했는지 잊지 않겠다.", "반드시 동생을 데리고 돌아갈 거야.", "주인공은 말없이 중앙 진입 장치를 회수했다."};
    OperationAdvance("주인공", replies[choice - 1]);
}

bool InteractOperation()
{
    using namespace StoryLayout;
    if (controlling || chapter.step < chapter.Index("C500")) return false;
    const auto* quest = chapter.Current();
    auto& o = levelOne.operation;
    if (Distance(player, OperationGate) < 60.)
    {
        player = spirit = camera = OperationEntry;
        ClearInput();
        return true;
    }
    if (Distance(player, OperationEntry) < 55.)
    {
        player = spirit = camera = OperationGate;
        ClearInput();
        return true;
    }
    if (o.opened && Distance(player, OperationCentral) < 55.)
    {
        player = spirit = camera = OperationFinalGate;
        ClearInput();
        return true;
    }
    if (o.opened && Distance(player, OperationFinalGate) < 58.)
    {
        player = spirit = camera = OperationCentral;
        ClearInput();
        return true;
    }
    if (!quest || !IsOperationTask(*quest) || OperationNeedsEntrance(*quest)) return false;
    if (quest->id == "C503_SUPPORT")
    {
        for (int i = 0; i < 2; ++i)
        {
            if (!(o.support & (1 << i)) && Distance(player, OperationSupport[i]) < 60.)
            {
                o.support |= 1 << i;
                if (i == 0) levelOne.gold += 25;
                else ++levelOne.stones;
                Say("추가 지원", OperationSiteText(i == 0 ? "op_support_person" : "op_support_relay"));
                ClearInput();
                return true;
            }
        }
    }
    if (Distance(player, OperationObjectivePosition(*quest)) >= 60.) return false;
    ClearInput();
    if (quest->id == "C500")
    {
        const char* ids[] = {"op_messenger", "op_letters", "op_anomaly"};
        const int i = CityNextBit(o.reports);
        o.reports |= 1 << i;
        if (o.reports == 7) OperationAdvance("일곱 번째 종", OperationSiteText(ids[i]));
        else { Say("전령의 보고", OperationSiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C501")
    {
        if (!(o.clinic & 1)) { o.clinic = 1; Say("임시 진료소", OperationSiteText("op_medic")); dialoguePending = true; }
        else { o.clinic = 3; OperationAdvance("구조 작전", OperationSiteText("op_clinic_record")); }
    }
    else if (quest->id == "C502")
    {
        const char* ids[] = {"op_diagram_a", "op_diagram_b", "op_diagram_c"};
        const int i = CityNextBit(o.diagram);
        o.diagram |= 1 << i;
        if (o.diagram == 7) OperationAdvance("세 중계 관문", OperationSiteText(ids[i]));
        else { Say("칠흔 도면", OperationSiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C503_SEVER")
    {
        ++o.separated;
        if (o.separated == 3) OperationAdvance("중계 차단 2 / 3", "두 주입 매개관의 연결이 끊기고 외부 주력이 분리되었다.");
        else Say("주입 차단", "외부 주력의 흐름이 약해졌다. " + std::to_string(o.separated) + " / 2");
    }
    else if (quest->id == "C503_DEFEND")
    {
        if (!operationDefenseActive)
        {
            SaveProgress(false);
            operationDefenseActive = true;
            operationPulseTime = 0;
            o.defended = 0;
            Say("역류 방어", "결계 주변을 벗어나지 말고, 첫 파동에 대비해 바깥쪽 밝은 띠로 이동해.");
        }
    }
    else if (quest->id == "C503_SUPPORT")
        OperationAdvance("중앙 관측실", "세 중계가 모두 끊겼다. 추가 지원 결과와 관계없이 중앙의 관측실에 접근할 수 있다.");
    else if (quest->id == "C505")
    {
        if (o.evidence == 3) chapter.choicePending = true;
        else
        {
            const int i = (o.evidence & 1) ? 1 : 0;
            o.evidence |= 1 << i;
            Say("실험 기록", OperationSiteText(i == 0 ? "op_evidence_a" : "op_evidence_b"));
            dialoguePending = true;
        }
    }
    else if (quest->id == "C506")
    {
        const char* ids[] = {"op_transport", "op_ward", "op_aid"};
        const int i = CityNextBit(o.assembly);
        o.assembly |= 1 << i;
        if (o.assembly == 7)
            OperationAdvance("구조대 집결 완료", "운반·결계·의무 담당의 준비가 끝났다. 중앙 통로를 열 준비를 하자.");
        else { Say("구조대", OperationSiteText(ids[i])); dialoguePending = true; }
    }
    else if (quest->id == "C507") chapter.choicePending = true;
    autoSaveTime = 30;
    return true;
}

bool UpdateOperation(const Chapter::Quest& quest)
{
    if (!IsOperationTask(quest)) return false;
    chapter.rewardPending = false;
    return true;
}

void UpdateOperationDefense(float dt)
{
    const auto* quest = chapter.Current();
    if (!operationDefenseActive || !quest || quest->id != "C503_DEFEND" || !ControlsActive()) return;
    auto& o = levelOne.operation;
    const WorldPoint focus = controlling ? spirit : player;
    const double distance = Distance(focus, StoryLayout::OperationDefense);
    if (distance > 145. || levelOne.Dead())
    {
        operationDefenseActive = false;
        operationPulseTime = 0;
        o.defended = 0;
        Say("역류 방어", "결계 범위를 벗어났다. 이 관문만 다시 도전할 수 있다.");
        return;
    }
    operationPulseTime += dt;
    if (operationPulseTime < OperationPulseDuration) return;
    operationPulseTime = 0;
    const bool outer = o.defended % 2 == 0;
    const bool safe = outer ? distance >= 55. && distance <= 112. : distance <= 45.;
    domainShake = (std::max)(domainShake, .14f);
    if (!safe)
    {
        levelOne.damageSpirit = controlling ? selectedCompanion : -1;
        levelOne.Hurt(16.f);
        Say("역류 충돌", "파동에 닿았다. 같은 안전 구간에서 다시 피하자.");
        return;
    }
    ++o.defended;
    if (o.defended == 3)
    {
        operationDefenseActive = false;
        OperationAdvance("중계 차단 3 / 3", "마지막 역류를 막았다. 필수 중계가 전부 차단되었다. 추가 지원을 진행해도 좋다.");
    }
    else Say("역류 방어", o.defended % 2 == 0 ? "다음 파동: 바깥쪽 밝은 띠." : "다음 파동: 결계 중심으로 이동.");
}

void RetryOperationDefense()
{
    operationDefenseActive = false;
    operationPulseTime = 0;
    levelOne.operation.defended = 0;
    ResetControls();
    controlling = false;
    levelOne.damageSpirit = -1;
    levelOne.health = levelOne.MaximumHealth();
    levelOne.hurtTime = levelOne.invulnerability = levelOne.dodgeTime = levelOne.dodgeCooldown = 0;
    levelOne.cooldown = levelOne.companionCooldown = 0;
    for (auto& member : levelOne.collection) member.health = 100;
    player = spirit = camera = {StoryLayout::OperationDefense.x, StoryLayout::OperationDefense.y + 125};
    dialoguePending = false;
    ClearInput();
    Say("역류 방어", "이 관문부터 다시 시작할 수 있습니다. 이미 차단한 중계와 소비 아이템 결과는 유지됩니다.");
}
