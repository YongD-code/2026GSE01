// Member definitions included inside Prototype; all layout lives here.
void WrappedText(
    float x, float y, float maxWidth, const std::string& value, Color color, int maxLines = 3)
{
    std::string line;
    float used = 0;
    int row = 0;
    for (size_t i = 0; i < value.size();)
    {
        const unsigned char lead = static_cast<unsigned char>(value[i]);
        const size_t bytes =
            lead < 128 ? 1 : ((lead & 0xe0) == 0xc0 ? 2 : ((lead & 0xf0) == 0xe0 ? 3 : 4));
        const float advance = lead < 128 ? 8.f : 16.f;
        if (used + advance > maxWidth || value[i] == '\n')
        {
            if (++row >= maxLines)
            {
                r.Text(x, y, line + "…", color);
                return;
            }
            r.Text(x, y, line, color);
            line.clear();
            used = 0;
            y += 23;
        }
        if (value[i] != '\n')
        {
            line += value.substr(i, bytes);
            used += advance;
        }
        i += bytes;
    }
    if (!line.empty())
        r.Text(x, y, line, color);
}

const char* CompletedStoryTitle() const
{
    if (chapter.quests.empty())
    {
        return "퀘스트 데이터 없음";
    }
    if (chapter.step > chapter.Index("E004"))
        return "주흔 · 이야기 완료";
    if (chapter.step > chapter.Index("C608"))
        return "6장 완료 · 살아 있다는 것";
    if (chapter.step > chapter.Index("C507"))
        return "5장 완료 · 일곱 번째 종";
    if (chapter.step > chapter.Index("C407"))
        return "4장 완료 · 계승자";
    if (chapter.step > chapter.Index("C307"))
        return "3장 완료 · 죽은 자의 도시";
    if (chapter.step > chapter.Index("C208"))
    {
        return "2장 완료 · 죽은 자의 도시";
    }
    if (chapter.step > chapter.Index("C203_LEDGER"))
    {
        return "숲 사당 조사 완료";
    }
    if (chapter.step > chapter.Index("C202_SEAL"))
    {
        return "성흔회 봉인사 제압 완료";
    }
    return chapter.step > chapter.Index("C201_LEDGER") ? "2장 초반 완료" : "1장 완료";
}

std::string ObjectiveHint() const
{
    const auto* quest = chapter.Current();
    if (!quest)
    {
        if (StoryRoom::At(player))
            return "귀환문에서 F로 필드에 돌아가기";
        return chapter.quests.empty() ? "퀘스트 데이터를 읽지 못했습니다."
                                      : std::string(CompletedStoryTitle()) + " · 자유 탐험";
    }
    return StoryObjectiveText(*quest);
}

UIRect JournalBounds() const
{
    const float w = (std::min)(940.f, float(width) - 40);
    const float h = (std::min)(690.f, float(height) - 40);
    return {(width - w) / 2, (height - h) / 2, w, h};
}

UIRect JournalTab(int tab) const
{
    const auto b = JournalBounds();
    const float w = (b.w - 64) / 5;
    return {b.x + 16 + tab * (w + 8), b.y + 48, w, 36};
}

UIRect JournalPageButton(int side) const
{
    const auto b = JournalBounds();
    return {side == 0 ? b.x + 16 : b.x + b.w - 116, b.y + b.h - 92, 100, 32};
}

std::vector<std::string> JournalEntries()
{
    std::vector<std::string> rows;
    auto add = [&](const std::string& text)
    {
        rows.push_back(text);
    };
    if (menuTab == 0)
    {
        add("성장 · 레벨 " + std::to_string(levelOne.level) + " / 경험치 " +
            std::to_string(levelOne.experience) + " / " +
            std::to_string(levelOne.RequiredExperience()));
        add("생명 · 체력 " + std::to_string(int(levelOne.health)) + " / " +
            std::to_string(int(levelOne.MaximumHealth())));
        add("소모품 · 회복물약 " + std::to_string(levelOne.potions) + "개 / H 사용");
        add("기타 · 강화석 " + std::to_string(levelOne.weaponStones) + " / 전리품 " +
            std::to_string(levelOne.spoils));
        add("소지금 · " + std::to_string(levelOne.gold) + "금 / 대장장이·잡화상에서 거래");
        add("공격 · 피해 " + std::to_string(int(levelOne.Damage())) + " / 무기 강화 +" +
            std::to_string(levelOne.weapon));
        add("발사 · 간격 " + std::to_string(levelOne.Interval()).substr(0, 4) + "초 / 사거리 " +
            std::to_string(int(levelOne.Range())));
        add("수집 · 자동 흡수 범위 " + std::to_string(int(levelOne.MagnetRange())) + " / 처치 " +
            std::to_string(levelOne.kills));
        if (captured && levelOne.ValidSpirit(selectedCompanion))
        {
            const auto& profile = SpiritCatalog::Combat(levelOne.collection[selectedCompanion].species);
            add(std::string("동행 · ") + profile.role + " / 공격력 " +
                std::to_string(int(std::round(levelOne.SpiritPower(selectedCompanion)))) +
                " / 주령 강화 +" + std::to_string(levelOne.spiritRank));
            add(std::string("주령 기본 공격 · ") + profile.basic);
            add(std::string("고유 능력 · ") + profile.passive);
        }
        add("기본 공격 · 좌클릭 / 커서 방향 공격");
        add(std::string("주인공 외형 · ") +
            (useProtagonistModel && protagonistModel.Ready() ? "입체 모델" : "기존 외형") +
            " / ESC 캐릭터 메뉴에서 전환");
        add(std::string("채집꾼 외형 · ") +
            (useGathererStudy && gathererSheet.Ready() ? "1차 보행 후보" : "기존 외형") +
            " / 게임 중 N 전환");
        add(std::string("주령 외형 · ") + (UsingSpiritModels() ? "2.5D 모델" : "기존 원화") +
            " / ESC 전투 메뉴에서 전환");
        for (int i = 0; i < 4; ++i)
        {
            add(std::string("QWER").substr(i, 1) + " · " + SkillName(SkillSet(), i) + " / 대기 " +
                std::to_string(int(std::ceil(skillTimers[SkillSet()][i]))) + "초");
            add(SkillDescription(SkillSet(), i));
        }
        add("지역 · " + std::string(world.Region(player)));
    }
    else if (menuTab == 1)
    {
        add("소모품 · 회복물약 " + std::to_string(levelOne.potions) + " / H로 본체 회복");
        add("기타 · 강화석 " + std::to_string(levelOne.weaponStones) + " / 주령석 " +
            std::to_string(levelOne.stones));
        add("기타 · 전리품 " + std::to_string(levelOne.spoils) + " / 소지금 " +
            std::to_string(levelOne.gold));
        add("봉인권 · 낡은 " + std::to_string(levelOne.tickets[0]) + " / 일반 " +
            std::to_string(levelOne.tickets[1]));
        add("봉인권 · 고급 " + std::to_string(levelOne.tickets[2]) + " / 인연 " +
            std::to_string(levelOne.tickets[3]) + " (사용처 잠김)");
        add("강화 재료 · 주령석 " + std::to_string(levelOne.stones) + " / 봉인사에게 강화");
        add("이야기 물품 · 성자의 잔재 " + std::to_string(levelOne.saintRemains));
        if (levelOne.resolvedBosses.count(1))
            add("이야기 물품 · 검은 파편 / 특수 봉인 조각");
        if (levelOne.complete || chapter.step > chapter.Index("C109_RELIC"))
            add("성유물 · 일곱 번째 종이 울리는 날, 문이 열린다.");
    }
    else if (menuTab == 3)
    {
        const auto* quest = chapter.Current();
        add(std::string("현재 목표 · ") + (quest ? quest->title.c_str() : CompletedStoryTitle()));
        add(ObjectiveHint());
        if (levelOne.city.welcome >= 2)
            add("도시 증언 · 빵 주령은 피란민과 길 잃은 아이들을 먹이려 했다.");
        if (levelOne.city.meal)
            add(levelOne.city.meal == 2 ? "도시 인연 · 공동 식사를 나눴다." : "도시 의뢰 · 보상을 받았다.");
        if (levelOne.city.evidence == 7)
            add("동생의 물증 · 이송 번호·손수건·둘만 아는 벽의 길 표시");
        if (levelOne.city.knightRelic)
            add("기사의 사연 · 이름 새긴 기사의 휘장을 찾고 있었다.");
        if (levelOne.city.knightChoice)
            add(levelOne.city.knightChoice == 1 ? "기사의 해결 · 진정" : "기사의 해결 · 결투");
        if (levelOne.city.archive == 7)
            add("기록관 · 백 년 전 참사와 최근 실험은 다른 사건. 지시자 마자크.");
        if (levelOne.resolvedBosses.count(StoryEncounter::MirrorFaces))
            add("기억의 핵 · 거울 회랑에서 회수");
        if (levelOne.lab.research == 7)
            add("연구 기록 · 라엔은 옛 기억을 계승한 별개의 존재. 마자크가 시설을 점거했다.");
        if (levelOne.lab.raenAnswer)
            add("라엔과의 대화 · 선택 " + std::to_string(levelOne.lab.raenAnswer));
        if (levelOne.lab.rescue == 5)
            add("구조 기록 · 관로 차단 → 외부 주력 분리 → 피해자 대피 완료");
        if (levelOne.lab.returnStudy == 3)
            add("귀환 조건 · 남아 있는 자아, 복구 가능한 원래 몸, 작동 장치");
        if (levelOne.lab.memoryChoice)
            add(levelOne.lab.memoryChoice == 1 ? "옛 기억 · 인연 봉인권에 보존" : "옛 기억 · 라엔에게 반환");
        if (levelOne.lab.route == 7)
            add("칠흔 도면 · 최종 의식장 이송 경로 확보");
        if (levelOne.lab.returned)
            add("귀환 결과 · 주인공 생존, 라엔의 옛 기억 일부 소모, 새 전승자 탄생");
        if (chapter.step >= chapter.Index("C500"))
        {
            const auto& op = levelOne.operation;
            const int relays = (levelOne.resolvedBosses.count(StoryEncounter::WarRelay) != 0) +
                               (op.separated == 3) + (op.defended == 3);
            add("칠흔 작전 · 중계 차단 " + std::to_string(relays) + " / 3");
            add("선택 지원 · " + std::to_string(CityCountBits(op.support)) + " / 2 (필수 아님)");
            if (op.evidence == 3)
                add("실험 기록 · 동생의 수용 체질 및 이름 은폐 의식 확인");
            if (op.response)
                add("마자크에 대한 응답 · " + std::to_string(op.response));
            if (op.assembly == 7)
                add("구조대 · 운반, 결계, 의무 담당 집결 완료");
            if (op.opened)
                add("중앙 통로 개방 · 귀환문으로 거점 복귀 가능");
        }
        if (chapter.step >= chapter.Index("C600"))
        {
            const auto& f = levelOne.finale;
            add("최종 기억 세계 · 기억 고정점 " + std::to_string(CityCountBits(f.anchors)) + " / 3");
            if (f.echoChoice)
                add(f.echoChoice == 1 ? "마지막 메아리 · 봉인" : f.echoChoice == 2 ? "마지막 메아리 · 해방" : "마지막 메아리 · 그대로 두기");
            if (f.remembered) add("기억 은폐 해제 완료 · 육체 복구는 별도 작업");
            if (f.rescue == 4) add("동생과 라엔 · 안전선 구조 완료, 생존 확정");
            if (f.coreDestroyed) add("마자크 패배 · 마지막 핵 파괴 완료");
            if (f.family) add("가족 재회 · 벨른 귀환 완료");
        }
        if (levelOne.resolvedBosses.count(StoryEncounter::EaterBoss) &&
            !(levelOne.finishedAdvancedRemnants & 1))
            add("고급 잔영 · 울음 먹는 자 / 공동묘지 묘역 내부");
        else if (levelOne.CanReplayBoss(StoryEncounter::EaterBoss))
            add("재도전 · 울음 먹는 자 / 묘역 입구에서 F");
        if (levelOne.resolvedBosses.count(StoryEncounter::SaintBoss) &&
            !(levelOne.finishedAdvancedRemnants & 2))
            add("고급 잔영 · 기도하지 않는 성자 / 예배당 결계문으로 재진입 가능");
        else if (levelOne.CanReplayBoss(StoryEncounter::SaintBoss))
            add("재도전 · 기도하지 않는 성자 / 예배당 결계문에서 F");
        if (chapter.step > chapter.Index("C202_SEAL"))
        {
            add("보관 중인 사건 물증 · 부서진 성흔 봉인");
            if (chapter.step <= chapter.Index("C203_RESULT"))
                add("다음 목적지 · 숲 사당 / 종을 듣는 자");
            else
            {
                const char* results[] = {"미결", "목 없는 순례자 계열 봉인", "정화", "성흔회 인계"};
                add(std::string("사당 처분 · ") + results[levelOne.shrineDisposition]);
                if (chapter.step > chapter.Index("C203_LEDGER"))
                    add("보관 중인 사건 물증 · 종 받침의 운송 인계표 / 성흔회 지휘관 추적");
            }
        }
        if (levelOne.garChoice)
        {
            const char* choices[] = {"", "신뢰의 출발점", "불신 · 외부 인계 기록", "조건부 협력"};
            add(std::string("가르 · ") + choices[levelOne.garChoice]);
            if (levelOne.garRecords & 1)
                add("물증 · 사당 운송 번호 확인");
            if (levelOne.garRecords & 2)
                add("물증 · 수도원과 폐수문의 운송 기록 일치");
            if (levelOne.garRecords & 4)
                add("물증 · 도시행 운송대장 / 동생과 일치하는 특징 / 죽은 자의 도시 위치");
        }
        else if (chapter.step > chapter.Index("C202_MARK"))
        {
            add("수도원 단서 · 폐수문 중계 창고에서 실종자 이송 표식 확인");
        }
        else if (chapter.step > chapter.Index("C201_LEDGER"))
        {
            add("다음 목적지 · 폐수문 중계 창고");
        }
        if (chapter.step > chapter.Index("P007_SEAL"))
        {
            add("보관 중인 사건 물증 · 검은 파편 / 특수 봉인 파편");
            add("같은 문양이 새겨진 두 파편. 판매·소모되지 않으며 이야기 진행과 함께 저장됩니다.");
        }
        if (CanCompareSaintSeal())
        {
            add("선택 조사 · 운송 장부 앞에서 F로 감금실의 결박 문양 대조");
        }
        else if (chapter.saintSealUnderstood)
        {
            add("수도원 단서 · 예배당 앞 의식의 봉인이 성자의 기도에 주력을 공급한다.");
            if (levelOne.resolvedBosses.count(StoryEncounter::SaintBoss) == 0)
            {
                add("봉인이 빛날 때 본체는 가까이서 F · 남겨진 자는 봉인을 조준해 W 기억의 결박");
            }
        }
        add("M으로 미니맵을 열어 초록색 목표를 확인하세요. 범위 밖 목표는 화살표로 표시됩니다.");
        add("완료한 이벤트 · " + std::to_string(chapter.step) + " / " +
            std::to_string(chapter.quests.size()));
        for (int i = 0; i < chapter.step && i < static_cast<int>(chapter.quests.size()); ++i)
        {
            add("완료 · " + chapter.quests[i].title);
            add(chapter.quests[i].dialogue);
        }
    }
    else
    {
        add("이동 · 우클릭 목적지 / S 정지 / Shift 달리기");
        add("전투 · 좌클릭 공격 / QWER 스킬 / Ctrl 회피");
        add("포획 · F 대화·조사·포획 / X 정화 / T 봉인권 선택");
        add("수집 · 가까운 아이템 자동 흡수 / 조종 중인 캐릭터 기준");
        add("주령 · B 조종과 QWER 전환 / 봉인사 강화 / 도감 N 동행 변경");
        add("기록 · Tab 기록창 / J 주령 / 1~5 탭 / [ ] 페이지");
        add("화면 · U HUD / K 피격 흔들림 / P 후처리 / O 블룸");
        add("화면 · M 미니맵 열기와 닫기 / ESC 캐릭터 메뉴에서 주인공 외형 전환");
        add("채집꾼 외형 · 게임 중 N 기존 외형과 1차 보행 후보 비교 / 도감의 N은 동행 변경");
        add("저장 · F5 저장 / F9 불러오기 / 안전할 때 자동 저장");
        add("저장 슬롯 · 최대 3개 / 현재 슬롯 " + std::to_string(activeSlot));
        add("메뉴 · ESC 열기·돌아가기 / 항목 마우스 클릭");
    }
    // Split long entries into two-line cards without dropping their remaining text.
    std::vector<std::string> cards;
    const float limit = JournalBounds().w - 72;
    for (const auto& text : rows)
    {
        std::string card;
        float used = 0;
        int lines = 1;
        for (size_t i = 0; i < text.size();)
        {
            const auto lead = static_cast<unsigned char>(text[i]);
            const size_t bytes = lead < 128              ? 1
                                 : (lead & 0xe0) == 0xc0 ? 2
                                 : (lead & 0xf0) == 0xe0 ? 3
                                                         : 4;
            const float advance = lead < 128 ? 8.f : 16.f;
            if (used + advance > limit || text[i] == '\n')
            {
                if (lines == 2)
                {
                    cards.push_back(card);
                    card.clear();
                    lines = 1;
                }
                else
                {
                    card += '\n';
                    ++lines;
                }
                used = 0;
            }
            if (text[i] != '\n')
            {
                card += text.substr(i, bytes);
                used += advance;
            }
            i += bytes;
        }
        if (!card.empty())
            cards.push_back(card);
    }
    return cards;
}

bool VisualJournal() const
{
    return menuTab == 1;
}

int JournalColumns() const
{
    return JournalBounds().w >= 700 ? 3 : 2;
}

int VisualCapacity() const
{
    return JournalColumns() * (std::max)(1, int((JournalBounds().h - 224) / 126));
}

int JournalItemCount()
{
    return menuTab == 1 ? 11 : menuTab == 2 ? SpiritCatalog::Count : int(JournalEntries().size());
}

UIRect JournalSlot(int index) const
{
    const auto b = JournalBounds();
    const int cols = JournalColumns();
    const float w = (b.w - 44 - (cols - 1) * 12) / cols;
    return {b.x + 22 + (index % cols) * (w + 12), b.y + 108 + (index / cols) * 126, w, 114};
}

void DrawJournalSlot(int index, int local)
{
    const auto box = JournalSlot(local);
    const bool selected = index >= 4 && index <= 6 && index - 4 == levelOne.selectedTicket;
    const Color accents[] = {Color(.85f, .30f, .42f),
                             Color(.26f, .55f, .86f),
                             Color(.55f, .35f, .82f),
                             Color(.20f, .64f, .52f)};
    const Color accent = accents[index % 4];
    r.Rect(box.x + 2, box.y + 3, box.w, box.h, Color(.18f, .23f, .35f, .18f));
    r.Rect(box.x, box.y, box.w, box.h, selected ? Color(1, .92f, .67f) : Color(.98f, .98f, 1));
    r.Rect(box.x, box.y, box.w, 4, accent);
    r.Rect(box.x + 10, box.y + 14, 62, 70, Color(.87f, .91f, .98f));
    SpriteAnimation pose;
    std::string name, info, action;
    const char* names[] = {"회복물약",
                           "강화석",
                           "주령석",
                           "전리품",
                           "낡은 부적",
                           "봉인 부적",
                           "고급 부적",
                           "인연 부적",
                           "성자의 잔재",
                           "검은 파편",
                           "성유물"};
    const int amounts[] = {levelOne.potions,
                           levelOne.weaponStones,
                           levelOne.stones,
                           levelOne.spoils,
                           levelOne.tickets[0],
                           levelOne.tickets[1],
                           levelOne.tickets[2],
                           levelOne.tickets[3],
                           levelOne.saintRemains,
                           int(levelOne.resolvedBosses.count(1)),
                           int(levelOne.complete || chapter.step > chapter.Index("C109_RELIC"))};
    const int icons[] = {2, 1, 3, 0, 4, 4, 4, 4, 3, 3, 3};
    lootSheets[icons[index]].Draw(
        r, {box.x + 41, box.y + 78}, 48, pose, Color(1, 1, 1), width, height);
    name = names[index];
    info = std::to_string(amounts[index]) + "개";
    action = index == 0                 ? "클릭 사용 · H"
             : index >= 4 && index <= 6 ? (selected ? "선택한 부적" : "클릭 선택")
             : index == 7               ? "사용처 잠김"
             : index >= 8               ? "이야기 물품"
                                        : "재료 · 상점 거래";
    const Color ink(.16f, .21f, .32f);
    WrappedText(box.x + 82, box.y + 32, box.w - 92, name, ink, 2);
    WrappedText(box.x + 82, box.y + 75, box.w - 92, info, ink, 1);
    r.Text(box.x + 10, box.y + 103, action, accent);
}

int JournalCapacity() const
{
    if (menuTab == 2)
    {
        return Bestiary::Layout(JournalBounds()).capacity;
    }
    return VisualJournal() ? VisualCapacity() : (std::max)(1, int((JournalBounds().h - 212) / 64));
}

void ChangeJournalPage(int delta)
{
    if (menuTab == 2 && Bestiary::Layout(JournalBounds()).compact && bestiaryDetailOpen)
    {
        ChangeBestiaryDetailPage(delta);
        return;
    }
    const int count =
        (std::max)(1, (JournalItemCount() + JournalCapacity() - 1) / JournalCapacity());
    journalPage = (std::max)(0, (std::min)(count - 1, journalPage + delta));
}

void JournalClick(int x, int y)
{
    for (int i = 0; i < 5; ++i)
        if (JournalTab(i).Contains(x, y))
        {
            menuTab = i;
            journalPage = 0;
            return;
        }
    if (menuTab == 2)
    {
        BestiaryClick(x, y);
        return;
    }
    if (VisualJournal())
    {
        for (int i = 0; i < JournalCapacity(); ++i)
        {
            const int index = journalPage * JournalCapacity() + i;
            if (index >= JournalItemCount() || !JournalSlot(i).Contains(x, y))
                continue;
            if (menuTab == 1 && index == 0)
                levelOne.UsePotion();
            else if (menuTab == 1 && index >= 4 && index <= 6)
                levelOne.selectedTicket = index - 4;
            return;
        }
    }
    for (int i = 0; i < 2; ++i)
        if (JournalPageButton(i).Contains(x, y))
            ChangeJournalPage(i == 0 ? -1 : 1);
}

void DrawJournal()
{
    if (menuTab == 2)
    {
        DrawBestiary();
        return;
    }
    const auto b = JournalBounds();
    const Color ivory(.16f, .21f, .32f), gold(.23f, .34f, .58f), muted(.38f, .43f, .54f);
    r.Rect(0, 0, float(width), float(height), Color(0, 0, 0, .76f));
    Panel(b.x, b.y, b.w, b.h);
    r.Rect(b.x + 4, b.y + 4, b.w - 8, b.h - 8, Color(.91f, .94f, .99f));
    r.Text(b.x + 20, b.y + 29, "여정 · 가방과 주령", gold, true);
    const char* tabs[] = {"능력치", "소지품", "주령", "이벤트", "도움"};
    for (int i = 0; i < 5; ++i)
        UIButton(JournalTab(i), tabs[i], menuTab == i);
    const auto rows = VisualJournal() ? std::vector<std::string>() : JournalEntries();
    const int capacity = JournalCapacity();
    const int pages = (std::max)(1, (JournalItemCount() + capacity - 1) / capacity);
    journalPage = (std::min)(journalPage, pages - 1);
    if (VisualJournal())
    {
        r.Text(b.x + 24,
               b.y + 105,
               "소지금 " + std::to_string(levelOne.gold) + "금 · 아이콘을 클릭하세요",
               gold);
        for (int i = 0; i < capacity && journalPage * capacity + i < JournalItemCount(); ++i)
            DrawJournalSlot(journalPage * capacity + i, i);
        if (JournalItemCount() == 0)
            r.Text(b.x + 30, b.y + 155, "포획한 주령이 여기에 표시됩니다.", muted);
    }
    else
        for (int i = 0; i < capacity && journalPage * capacity + i < int(rows.size()); ++i)
        {
            const float y = b.y + 104 + i * 64;
            r.Rect(b.x + 16, y, b.w - 32, 54, Color(.98f, .98f, 1));
            r.Rect(b.x + 16, y, 2, 54, Color(.29f, .40f, .42f));
            WrappedText(b.x + 28, y + 21, b.w - 56, rows[journalPage * capacity + i], ivory, 2);
        }
    UIButton(JournalPageButton(0), "이전 [");
    UIButton(JournalPageButton(1), "다음 ]");
    r.Text(b.x + b.w * .5f - 25,
           b.y + b.h - 70,
           std::to_string(journalPage + 1) + " / " + std::to_string(pages),
           gold);
    r.Rect(b.x + 16, b.y + b.h - 48, b.w - 32, 32, Color(.83f, .88f, .96f));
    WrappedText(b.x + 28, b.y + b.h - 26, b.w - 56, saveStatus, muted, 1);
}

UIRect MinimapBounds() const
{
    const float size = (std::min)(180.f, float(height) * .32f);
    return {float(width) - size - 12, 12, size, size};
}

void DrawMinimap()
{
    const auto box = MinimapBounds();
    Panel(box.x, box.y, box.w, box.h);
    const float cx = box.x + box.w * .5f;
    const float cy = box.y + box.h * .55f;
    const float radius = box.w * .5f - 12;
    const float scale = radius / 460.f;
    const WorldPoint focus = controlling ? spirit : player;
    auto project = [&](WorldPoint at)
    {
        const double dx = at.x - focus.x, dy = at.y - focus.y;
        return Point{cx + float((dx - dy) * .85) * scale,
                     cy + float((dx + dy) * .43) * scale};
    };
    auto inside = [&](Point p)
    {
        return p.x > box.x + 8 && p.x < box.x + box.w - 8 && p.y > box.y + 27 &&
               p.y < box.y + box.h - 20;
    };
    // The same road predicate used by world terrain; no distance text.
    const auto tx = static_cast<World::Coordinate>(std::floor(focus.x / 64));
    const auto ty = static_cast<World::Coordinate>(std::floor(focus.y / 64));
    for (int y = -12; y <= 12; ++y)
    {
        for (int x = -12; x <= 12; ++x)
        {
            const Point p = project({double(tx + x) * 64 + 32, double(ty + y) * 64 + 32});
            if (inside(p) && World::Road(tx + x, ty + y))
            {
                r.Rect(p.x - 2, p.y - 2, 4, 4, Color(.34f, .36f, .30f));
            }
        }
    }
    for (const auto& object : villageObjects)
    {
        const Point p = project({object.x + object.w * .5, object.y + object.d * .5});
        if (inside(p))
        {
            r.Rect(p.x - 3, p.y - 3, 6, 6, Color(.65f, .59f, .43f));
        }
    }
    for (const auto& person : population.people)
    {
        const auto at = project(person.position);
        if (inside(at))
        {
            r.Ellipse(at.x,
                      at.y,
                      1.5f,
                      1.5f,
                      person.mailId >= 0 ? Color(1.f, .76f, .3f) : Color(.5f, .7f, .8f));
        }
    }
    const auto room = CemeteryRoom::Bounds();
    const WorldPoint corners[] = {{room.x, room.y},
                                  {room.x + room.w, room.y},
                                  {room.x + room.w, room.y + room.d},
                                  {room.x, room.y + room.d}};
    for (int i = 0; i < 4; ++i)
    {
        const Point a = project(corners[i]), b = project(corners[(i + 1) % 4]);
        if (inside(a) && inside(b))
        {
            r.Line(a, b, 1.5f, Color(.66f, .58f, .74f));
        }
    }
    for (const auto& site : StoryLayout::Sites())
    {
        const Point p = project(StoryPosition(site));
        if (inside(p) && StoryVisible(site))
        {
            const auto* quest = chapter.Current();
            const bool optionalSupport = quest && quest->id == "C503_SUPPORT" &&
                ((site.id == "op_support_person" && !(levelOne.operation.support & 1)) ||
                 (site.id == "op_support_relay" && !(levelOne.operation.support & 2)));
            r.Ellipse(p.x, p.y, optionalSupport ? 3.f : 2.f, optionalSupport ? 3.f : 2.f,
                      optionalSupport ? Color(.92f, .66f, .27f) : Color(.56f, .69f, .76f));
        }
    }
    for (const auto& enemy : levelOne.enemies)
    {
        if (enemy.health > 0 && enemy.weakened && StoryEncounter::AdvancedCapture(enemy.boss))
        {
            const auto p = project(enemy.position);
            if (inside(p))
                r.Ellipse(p.x, p.y, 4, 4, Color(1.f, .76f, .25f));
        }
    }
    if (const auto* quest = chapter.Current())
    {
        WorldPoint target = StoryObjectivePosition(*quest);
        for (const auto& enemy : levelOne.enemies)
        {
            if ((quest->trigger == "fight" || quest->trigger == "first_capture" ||
                 quest->trigger == "survive") &&
                enemy.boss == quest->amount && enemy.health > 0)
            {
                target = enemy.position;
                break;
            }
        }
        const Point p = project(target);
        const Color green(.2f, 1.f, .36f);
        if (inside(p))
        {
            r.Ellipse(p.x, p.y, 4, 4, green);
        }
        else
        {
            const float dx = p.x - cx;
            const float dy = p.y - cy;
            const float horizontal = radius / (std::max)(.001f, std::abs(dx));
            const float vertical = (radius - 18) / (std::max)(.001f, std::abs(dy));
            const float t = (std::min)(horizontal, vertical);
            const float length = (std::max)(.001f, std::hypot(dx, dy));
            const float ux = dx / length;
            const float uy = dy / length;
            const Point tip = {cx + dx * t, cy + dy * t};
            r.Triangle(tip,
                       {tip.x - ux * 10 - uy * 5, tip.y - uy * 10 + ux * 5},
                       {tip.x - ux * 10 + uy * 5, tip.y - uy * 10 - ux * 5},
                       green);
        }
    }
    else if (const auto* arena = StoryRoom::At(player))
    {
        const Point p = project(StoryRoom::Entry(*arena));
        if (inside(p))
            r.Ellipse(p.x, p.y, 4, 4, Color(.2f, 1.f, .36f));
    }
    if (captured)
    {
        const auto other = project(controlling ? player : spirit);
        if (inside(other))
        {
            r.Ellipse(other.x, other.y, 3, 3, Color(.45f, .8f, 1.f));
        }
    }
    r.Triangle({cx, cy - 5}, {cx - 4, cy + 4}, {cx + 4, cy + 4}, Color(1, 1, 1));
    const auto* arena = StoryRoom::At(focus);
    const char* arenaNames[] = {
        "순례길", "감금실", "수호전당", "기도 안뜰", "수도사 내전", "성자 예배당", "봉인진", "거울 회랑",
        "실패 계승실", "칠흔 동력실", "전쟁·배신 전당", "중앙 관측실", "칠흔 중앙 의식장", "이름의 의식실"};
    r.Text(box.x + 10,
           box.y + 20,
           arena                           ? arenaNames[arena->slot]
           : CemeteryRoom::Contains(focus) ? "봉인 묘역"
                                           : world.Region(focus),
           Color(.85f, .83f, .72f));
    r.Text(box.x + 8, box.y + box.h - 5, "목표", Color(.2f, 1.f, .36f));
    r.Text(box.x + box.w - 44, box.y + box.h - 5, "잔영", Color(1.f, .76f, .25f));
}

UIRect QuestTrackerBounds() const
{
    const float available = (minimapVisible ? MinimapBounds().x : float(width)) - 32;
    return {20, 144, (std::min)(height < 550 ? 200.f : 340.f, available), 126};
}

void DrawQuestTracker()
{
    const auto box = QuestTrackerBounds();
    const auto* quest = chapter.Current();
    const Color text(.9f, .9f, .85f), muted(.65f, .72f, .76f), gold(.95f, .79f, .48f);
    float progress = 0;
    std::string counter = "0 / 1";
    if (!quest)
    {
        progress = chapter.quests.empty() ? 0.f : 1.f;
        counter = chapter.quests.empty() ? "확인 필요" : "100%";
    }
    else if (quest->id == "P007" || quest->id == "P007_SEAL")
    {
        const int completed = quest->id == "P007_SEAL" ? 2 : cemeteryEngaged ? 1 : 0;
        progress = completed / 3.f;
        counter = std::to_string(completed) + " / 3";
    }
    else if (quest->trigger == "survive")
    {
        progress = chapter.rewardPending ? 0.f : (std::min)(1.f, storyTrialTime / 5.f);
        counter = std::to_string(int(progress * 100)) + "%";
    }
    else if (quest->id == "C201")
    {
        const int defeated = DefeatedOrderGuards();
        const auto total = StoryLayout::OrderGuards.size();
        progress = float(defeated) / total;
        counter = std::to_string(defeated) + " / " + std::to_string(total);
    }
    else if (quest->id == "C203")
    {
        const int done = ShrineProgress();
        progress = done / 4.f;
        counter = std::to_string(done) + " / 4";
    }
    else if (quest->id == "C205")
    {
        for (const auto& enemy : levelOne.enemies)
        {
            if (enemy.boss == StoryEncounter::Gar && enemy.health > 0)
            {
                progress =
                    (std::max)(0.f, (std::min)(1.f, (1.f - enemy.health / enemy.maximum) / .9f));
                break;
            }
        }
        counter = std::to_string(int(progress * 100)) + "%";
    }
    else if (quest->id == "C207")
    {
        const int done = (levelOne.garRecords & 1 ? 1 : 0) + (levelOne.garRecords & 2 ? 1 : 0) +
                         (levelOne.garRecords & 4 ? 1 : 0);
        progress = done / 3.f;
        counter = std::to_string(done) + " / 3";
    }
    else if (IsCityTask(*quest))
    {
        const auto count = CityTaskProgress(*quest);
        progress = float(count.first) / count.second;
        counter = std::to_string(count.first) + " / " + std::to_string(count.second);
    }
    else if (IsFinalTask(*quest))
    {
        const auto count = FinalTaskProgress(*quest);
        progress = float(count.first) / count.second;
        counter = std::to_string(count.first) + " / " + std::to_string(count.second);
        if (quest->id == "C607" && storyArena == StoryEncounter::FinalCurse && levelOne.finale.seals == 7)
        {
            int patterns = 0;
            for (int i = 0; i < 7; ++i) patterns += (finalPatternMask >> i) & 1;
            counter = std::to_string(patterns) + " / 7";
            progress = (std::min)(1.f, (float(patterns) + finalPatternTime / FinalPatternDuration()) / 7.f);
        }
    }
    else if (IsOperationTask(*quest))
    {
        const auto count = OperationTaskProgress(*quest);
        progress = float(count.first) / count.second;
        counter = std::to_string(count.first) + " / " + std::to_string(count.second);
        if (quest->id == "C503_DEFEND" && operationDefenseActive)
            progress = (float(count.first) + operationPulseTime / OperationPulseDuration) / count.second;
    }
    else if (IsLabTask(*quest))
    {
        const auto count = LabTaskProgress(*quest);
        progress = float(count.first) / count.second;
        counter = std::to_string(count.first) + " / " + std::to_string(count.second);
        if (quest->id == "C405" && !levelOne.lab.evacuated)
        {
            progress = labDefenseTime / LabDefenseDuration * .5f;
            counter = std::to_string(int(labDefenseTime)) + " / " + std::to_string(int(LabDefenseDuration)) + "초";
        }
    }
    else
    {
        const bool encounter = quest->trigger == "fight" || quest->trigger == "first_capture";
        const bool complete = encounter ? levelOne.resolvedBosses.count(quest->amount) != 0
                                        : quest->trigger == "skill" && !chapter.rewardPending &&
                                              levelOne.skillsUsed > 0;
        progress = complete ? 1.f : 0.f;
        counter = complete ? "1 / 1" : "0 / 1";
    }
    Panel(box.x, box.y, box.w, box.h);
    r.Text(box.x + 12, box.y + 21, "현재 퀘스트", gold);
    r.Text(box.x + box.w - 90, box.y + 21, counter, gold);
    WrappedText(box.x + 12,
                box.y + 44,
                box.w - 24,
                quest && (quest->id == "P007" || quest->id == "P007_SEAL") ? "묘지의 인위적인 봉인"
                : quest                                                    ? quest->title
                                                                           : CompletedStoryTitle(),
                text,
                1);
    WrappedText(box.x + 12, box.y + 66, box.w - 24, ObjectiveHint(), muted, 2);
    r.Rect(box.x + 12, box.y + 101, box.w - 24, 5, Color(.16f, .20f, .23f));
    if (progress > 0)
    {
        r.Rect(box.x + 12, box.y + 101, (box.w - 24) * progress, 5, gold);
    }
    r.Text(box.x + 12,
           box.y + 120,
           "완료 " + std::to_string(chapter.step) + " / " + std::to_string(chapter.quests.size()),
           muted);
}

UIRect ChildDialogueButton(int index) const
{
    const float w = (std::min)(640.f, float(width) - 40);
    return {(width - w) / 2 + 24, (height - 190.f) / 2 + 64 + index * 56, w - 48, 44};
}

UIRect ShrineChoiceButton(int index) const
{
    const float w = (std::min)(640.f, float(width) - 40);
    return {(width - w) / 2 + 24, (height - 306.f) / 2 + 112 + index * 44, w - 48, 38};
}

UIRect MessageBounds() const
{
    const bool beside = hudVisible && height < 550;
    const float left = beside ? QuestTrackerBounds().x + QuestTrackerBounds().w + 12 : 20;
    const float w = (std::min)(760.f, width - left - 20);
    const float y = beside && minimapVisible
                        ? (std::max)(height - 262.f, MinimapBounds().y + MinimapBounds().h + 12)
                        : height - 262.f;
    return {beside ? left : (width - w) / 2, y, w, 130};
}

void ResetTutorialDisplay()
{
    activeTutorial = -1;
    tutorialTime = 0;
    tutorialClock = {};
    tutorialPainted = false;
}

void UpdateTutorialDisplay()
{
    if (tutorialPainted && windowFocused && ControlsActive())
    {
        const auto now = FrameProfiler::Clock::now();
        tutorialTime -= std::chrono::duration<float>(now - tutorialClock).count();
        tutorialClock = now;
        if (tutorialTime <= 0)
        {
            ResetTutorialDisplay();
        }
    }
    else
    {
        tutorialClock = {};
    }
    tutorialPainted = false;
}

bool DrawTutorial()
{
    if ((activeTutorial < 0 && tutorials.pending == 0) || !windowFocused || openingFade > 0 ||
        !ControlsActive() ||
        std::any_of(skillEffects.begin(),
                    skillEffects.end(),
                    [this](const SkillEffect& effect)
                    {
                        return effect.slot == 3 && effect.age < RealmOpening(effect) + .18f;
                    }))
    {
        return false;
    }
    if (activeTutorial < 0)
    {
        for (int id = 0; id < Tutorials::Count; ++id)
        {
            const auto bit = Tutorials::Mask{1} << id;
            if ((tutorials.pending & bit) != 0)
            {
                activeTutorial = id;
                tutorialTime = Tutorials::DisplaySeconds;
                tutorials.Remember(bit);
                if (activeSlot > 0)
                {
                    tutorialsSeenBySlot[activeSlot - 1] |= bit;
                }
                break;
            }
        }
    }

    const auto& tip = Tutorials::Tips[activeTutorial];
    if (tutorialClock == FrameProfiler::Clock::time_point{})
    {
        tutorialClock = FrameProfiler::Clock::now();
    }
    const auto box = MessageBounds();
    Panel(box.x, box.y, box.w, box.h);
    const Color accent(.56f, .85f, 1.f);
    WrappedText(box.x + 16, box.y + 27, box.w - 32, std::string("안내 · ") + tip.title, accent, 1);
    WrappedText(box.x + 16, box.y + 54, box.w - 32, tip.instruction, Color(.88f, .85f, .77f), 3);
    r.Rect(box.x + 16,
           box.y + box.h - 12,
           (box.w - 32) * tutorialTime / Tutorials::DisplaySeconds,
           3,
           accent);
    tutorialPainted = true;
    return true;
}

std::vector<std::string> DialoguePages() const
{
    const float limit = (std::max)(16.f, MessageBounds().w - 32);
    std::vector<std::string> lines;
    std::string line;
    float used = 0;
    for (size_t i = 0; i < message.size();)
    {
        const unsigned char lead = static_cast<unsigned char>(message[i]);
        const size_t bytes =
            lead < 128 ? 1 : ((lead & 0xe0) == 0xc0 ? 2 : ((lead & 0xf0) == 0xe0 ? 3 : 4));
        const float advance = lead < 128 ? 8.f : 16.f;
        if (message[i] == '\n' || (!line.empty() && used + advance > limit))
        {
            lines.push_back(line);
            line.clear();
            used = 0;
        }
        if (message[i] != '\n')
        {
            line += message.substr(i, bytes);
            used += advance;
        }
        i += bytes;
    }
    if (!line.empty() || lines.empty())
        lines.push_back(line);
    std::vector<std::string> pages;
    for (size_t i = 0; i < lines.size(); ++i)
    {
        if (i % 3 == 0)
            pages.emplace_back();
        else
            pages.back() += '\n';
        pages.back() += lines[i];
    }
    return pages;
}

void HUD()
{
    if (storyScene != StoryScene::None)
    {
        DrawStorySceneOverlay();
        return;
    }
    if (titleScreen || slotMode != SlotMode::Closed)
    {
        DrawFront();
        return;
    }
    const Color ivory(.88f, .85f, .77f), muted(.60f, .67f, .69f), gold(.85f, .7f, .43f);
    const float sw = float(width), sh = float(height);
    if (width < 480 || height < 360)
    {
        r.Text(12, 28, "창을 넓혀 주세요. ESC 메뉴", ivory);
        return;
    }
    if (!serviceNpc.empty())
    {
        DrawService();
        return;
    }
    if (pauseMenu && !journal)
    {
        DrawPauseMenu();
        return;
    }
    if (journal)
    {
        DrawJournal();
        return;
    }
    if (chapter.choicePending || levelOne.Dead())
    {
        r.Rect(0, 0, sw, sh, Color(0, 0, 0, .76f));
        if (FinalChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 29, "마지막 메아리 · 선택", gold, true);
            WrappedText(x + 24, y + 57, w - 48, FinalChoiceQuestion(), ivory, 2);
            const auto labels = FinalChoiceLabels();
            for (int i = 0; i < 4; ++i)
                UIButton(ShrineChoiceButton(i), labels[i]);
            return;
        }
        if (OperationChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 29, "일곱 번째 종 · 선택", gold, true);
            WrappedText(x + 24, y + 57, w - 48, OperationChoiceQuestion(), ivory, 2);
            const auto labels = OperationChoiceLabels();
            for (int i = 0; i < 4; ++i)
                if (labels[i][0]) UIButton(ShrineChoiceButton(i), labels[i]);
            return;
        }
        if (LabChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 29, "계승자 · 기억의 선택", gold, true);
            WrappedText(x + 24, y + 57, w - 48, LabChoiceQuestion(), ivory, 2);
            const auto labels = LabChoiceLabels();
            for (int i = 0; i < 4; ++i)
                if (labels[i][0]) UIButton(ShrineChoiceButton(i), labels[i]);
            return;
        }
        if (CityChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 29, "죽은 자의 도시 · 기억의 선택", gold, true);
            WrappedText(x + 24, y + 57, w - 48, CityChoiceQuestion(), ivory, 2);
            const auto labels = CityChoiceLabels();
            for (int i = 0; i < 4; ++i)
                if (labels[i][0]) UIButton(ShrineChoiceButton(i), labels[i]);
            return;
        }
        if (GarChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 29, "성흔기사 가르 · 결투의 끝", gold, true);
            WrappedText(x + 24,
                        y + 57,
                        w - 48,
                        "가르는 검을 내려놓았다. 선택은 이후 관계와 지원에 반영된다.",
                        ivory,
                        2);
            const char* labels[] = {
                "1  살려둔다", "2  마지막 공격 시도", "3  성유물 정보를 요구한다", "4  돌아가기"};
            for (int i = 0; i < 4; ++i)
                UIButton(ShrineChoiceButton(i), labels[i]);
            return;
        }
        if (ShrineChoiceOpen())
        {
            const float w = (std::min)(640.f, sw - 40), x = (sw - w) / 2;
            const float y = (sh - 306.f) / 2;
            Panel(x, y, w, 306);
            r.Text(x + 24, y + 28, "종을 듣는 자 · 잔향의 선택", gold, true);
            const char* tickets[] = {"낡은 봉인권", "봉인권", "고급 봉인권"};
            r.Text(x + 24,
                   y + 53,
                   std::string("T · ") + tickets[levelOne.selectedTicket] + " " +
                       std::to_string(levelOne.tickets[levelOne.selectedTicket]) + "장 · 성공 " +
                       std::to_string(int(levelOne.captureRules.normalChance * 100)) + "%",
                   ivory);
            WrappedText(x + 24,
                        y + 77,
                        w - 48,
                        levelOne.notice.empty() ? "모든 선택에서 인계표를 얻을 수 있습니다."
                                                : levelOne.notice,
                        ivory,
                        2);
            const char* labels[] = {
                "1  봉인권으로 포획", "2  원념 정화", "3  성흔회에 인계", "4  돌아가기"};
            for (int i = 0; i < 4; ++i)
            {
                UIButton(ShrineChoiceButton(i), labels[i]);
            }
            return;
        }
        const float w = (std::min)(640.f, sw - 40), h = 190.f;
        const float x = (sw - w) / 2, y = (sh - h) / 2;
        Panel(x, y, w, h);
        r.Text(x + 24,
               y + 36,
               chapter.choicePending ? "아이와 대화" : "불씨가 꺼졌습니다",
               gold,
               true);
        if (chapter.choicePending)
        {
            const char* choices[] = {"1  대화하기", "2  종료하기"};
            for (int i = 0; i < 2; ++i)
                UIButton(ChildDialogueButton(i), choices[i]);
        }
        else
        {
            UIButton({x + 24, y + 62, w - 48, 44},
                     (chapter.Current() && chapter.Current()->id == "C605_RESCUE") ? "R  두 사람의 호송 재도전"
                     : operationDefenseActive ? "R  역류 방어 관문 재도전"
                     : storyArena        ? "R  전투 공간 입구에서 재도전"
                     : CityBattle()    ? "R  도시의 조사 지점에서 재도전"
                     : ShrineBattle()  ? "R  숲 사당에서 재도전"
                     : garEngaged      ? "R  가르 결투장에서 재도전"
                     : cemeteryEngaged ? "R  묘역 입구에서 재도전"
                     : FinalCheckpointAvailable() ? "R  안전 거점에서 재시작"
                                       : "F9  저장된 여정 불러오기");
            UIButton({x + 24, y + 120, w - 48, 44},
                     storyArena || garEngaged || cemeteryEngaged || ShrineBattle() || CityBattle() ||
                     operationDefenseActive || FinalCheckpointAvailable()
                         ? "F9  저장된 여정 불러오기"
                         : "R  처음부터 시작");
        }
        return;
    }
    if (hudVisible)
    {
        const float hpw = width >= 760 ? 260.f : 200.f;
        const float shownHealth =
            controlling ? levelOne.collection[selectedCompanion].health : levelOne.health;
        const float shownMaximum = controlling ? 100.f : levelOne.MaximumHealth();
        const bool companionSealed = levelOne.orderSeal.Blocks(selectedCompanion);
        std::string status =
            companionSealed
                ? "동행 주령 봉쇄 · " +
                      std::to_string(int(std::ceil(levelOne.orderSeal.remaining))) + "초"
            : controlling ? "주령 조종 · 본체 무적"
                          : "성장 " + std::to_string(levelOne.level);
        if (controlling && !companionSealed && levelOne.ValidSpirit(selectedCompanion))
        {
            const auto& member = levelOne.collection[selectedCompanion];
            if (member.species == SpiritCatalog::Pilgrim)
                status = "주령 조종 · 연속 타격 " + std::to_string(member.basicChain) + "/3";
            else if (member.species == SpiritCatalog::Hands)
                status = "주령 조종 · 반격 충전 " + std::to_string(member.guardCharge) + "/3";
        }
        Panel(20, 20, hpw, 112);
        r.Text(34, 43, status, gold);
        r.Text(34,
               67,
               (controlling ? "주령 체력 " : "체력 ") + std::to_string(int(shownHealth)) + " / " +
                   std::to_string(int(shownMaximum)),
               ivory);
        r.Rect(34, 77, hpw - 28, 8, Color(.2f, .1f, .12f));
        r.Rect(34, 77, (hpw - 28) * shownHealth / shownMaximum, 8, Color(.72f, .3f, .28f));
        r.Rect(34,
               99,
               (hpw - 28) * (levelOne.level == 20
                                 ? 1.f
                                 : float(levelOne.experience) / levelOne.RequiredExperience()),
               4,
               gold);
        if (controlling && levelOne.ValidSpirit(selectedCompanion))
        {
            const auto& member = levelOne.collection[selectedCompanion];
            const int charge = member.species == SpiritCatalog::Pilgrim ? member.basicChain
                               : member.species == SpiritCatalog::Hands ? member.guardCharge : -1;
            if (charge >= 0)
                for (int i = 0; i < 3; ++i)
                    r.Rect(34 + i * (hpw - 28) / 3, 115, (hpw - 28) / 3 - 3, 4,
                           i < charge ? Color(1.f, .68f, .22f) : Color(.25f, .21f, .24f));
        }
        else
            r.Rect(34, 115, (hpw - 28) *
                       (1.f - (std::min)(1.f, levelOne.dodgeCooldown / levelOne.combat.dodgeWait)),
                   4, Color(.3f, .75f, .9f));
    }
    if (hudVisible)
    {
        DrawQuestTracker();
    }
    if (minimapVisible)
    {
        DrawMinimap();
    }
    DrawSkillBar();
    const float dockW = (std::min)(850.f, sw - 40), dockX = (sw - dockW) / 2;
    if (saveStatusTime > 0)
    {
        const float statusX =
            hudVisible && sh < 410 ? QuestTrackerBounds().x + QuestTrackerBounds().w + 12 : dockX;
        const float statusW = (std::min)(dockW, sw - statusX - 20);
        Panel(statusX, sh - 122, statusW, 38);
        WrappedText(statusX + 14, sh - 97, statusW - 28, "저장 · " + saveStatus, muted, 1);
    }
    if (hudVisible)
        r.Text(20, sh - 12, "ESC 메뉴 · Ctrl 회피 · M 미니맵 · Tab 기록", muted);

    std::string heading, body;
    const auto* nearbyStory = NearbyStory();
    const auto* saint = dialoguePending ? nullptr : NearbySaintSeal();
    const bool compareLedger =
        !dialoguePending && nearbyStory && nearbyStory->id == "ledger" && CanCompareSaintSeal();
    const int advanced = levelOne.Capturable(player, true);
    const int weak = dialoguePending || controlling || saint || compareLedger ? -1
                     : advanced >= 0 && levelOne.selectedTicket == 2 && levelOne.tickets[2] > 0
                         ? advanced
                     : IsStoryObjective(nearbyStory) ? -1
                                                     : levelOne.Capturable(player);
    if (saint)
    {
        heading = "의식의 봉인";
        body =
            saint->SaintSealExposed() ? "F · 봉인 끊기" : "성자가 기도를 시작하면 봉인이 빛납니다.";
    }
    else if (compareLedger)
    {
        heading = nearbyStory->name;
        body = "F · 감금실의 결박 문양과 대조";
    }
    else if (!dialoguePending && NearShrineSpirit())
    {
        heading = "종을 듣는 자";
        body = "F · 포획 / 정화 / 성흔회 인계";
    }
    else if (weak >= 0)
    {
        const char* tickets[] = {"낡은 봉인권", "봉인권", "고급 봉인권"};
        const auto& remnant = levelOne.enemies[weak];
        const float chance = levelOne.CaptureChance(remnant);
        heading = std::string(StoryEncounter::AdvancedCapture(remnant.boss) ? "고급 잔영 · 포획 "
                                                                            : "주령 잔영 · 포획 ") +
                  std::to_string(int(std::round(chance * 100))) + "%";
        heading +=
            levelOne.enemies[weak].remnantTime < 0
                ? " · 퀘스트 보호"
                : " · " + std::to_string(int(std::ceil(levelOne.enemies[weak].remnantTime))) + "초";
        body = levelOne.enemies[weak].boss == 5
                   ? "낡은 봉인권 · 라엔 지원\nF 첫 봉인 / 튜토리얼 잔영은 사라지지 않습니다."
               : StoryEncounter::AdvancedCapture(remnant.boss)
                   ? "고급 봉인권 " + std::to_string(levelOne.tickets[2]) + "장 · T 선택\n" +
                         (levelOne.selectedTicket == 2 ? "F 포획 / X 정화 · 소멸 시 보스 재도전 가능"
                                                       : "고급 봉인권을 선택하세요.")
                   : std::string("T 선택 · ") + tickets[levelOne.selectedTicket] + " " +
                         std::to_string(levelOne.tickets[levelOne.selectedTicket]) +
                         "장\nF 포획 / X 정화";
    }
    else if (DrawTutorial())
    {
        return;
    }
    else if (messageTime > 0 || dialoguePending)
    {
        heading = speaker + (dialoguePending ? (talkingResident >= 0 ? " · F / Enter 대화 종료"
                                                                     : " · F / Enter 계속")
                                             : " · 알림");
        body = message;
        if (dialoguePending)
        {
            const auto pages = DialoguePages();
            dialoguePage = (std::min)(dialoguePage, int(pages.size()) - 1);
            body = pages[dialoguePage];
            heading = speaker + " · F / Enter " +
                      (dialoguePage + 1 < int(pages.size()) ? "다음" : "대화 종료") + " · " +
                      std::to_string(dialoguePage + 1) + " / " + std::to_string(pages.size());
        }
    }
    else
    {
        const WorldPoint collector = controlling ? spirit : player;
        const LevelOne::Loot* nearest = nullptr;
        double distance = 65;
        for (const auto& item : levelOne.loot)
        {
            const double current = Distance(item.position, collector);
            if (current < distance)
            {
                nearest = &item;
                distance = current;
            }
        }
        if (nearest)
        {
            const char* names[] = {"경험치 조각", "무기 강화석", "회복물약", "주령석", "봉인권"};
            heading = "주변 전리품";
            body = std::string(names[static_cast<int>(nearest->kind)]) + " · 가까이 가면 자동 흡수";
        }
        else if (!controlling && !CemeteryCleared() && Distance(player, CemeteryRoom::Gate()) < 70)
        {
            heading = "울음을 삼킨 묘역";
            const auto* current = chapter.Current();
            body = cemeteryEngaged ? "전투 중에는 봉인문이 열리지 않습니다."
                   : current && current->id == "P007"
                       ? "F · 보스 묘역 진입"
                       : "라엔과 첫 봉인을 마친 뒤 진입할 수 있습니다.";
        }
        else if (const auto* site = nearbyStory)
        {
            heading = site->name;
            body = site->kind == StoryLayout::Kind::Evidence ? "F · 조사" : "F · 대화";
        }
        else if (NearbyResident())
        {
            heading = "마을 주민";
            body = "F · 대화하기";
        }
        else if (Nearby() >= 0)
        {
            const char* hints[] = {"F · 아이와 대화", "F · 라엔과 대화", "", "F · 불가에서 회복"};
            heading = "상호작용";
            body = hints[Nearby()];
        }
    }
    if (!body.empty())
    {
        const auto box = MessageBounds();
        Panel(box.x, box.y, box.w, box.h);
        WrappedText(box.x + 16, box.y + 27, box.w - 32, heading, gold, 1);
        r.Rect(box.x + 16, box.y + 38, box.w - 32, 1, Color(.28f, .34f, .35f));
        WrappedText(box.x + 16, box.y + 61, box.w - 32, body, ivory, 3);
    }
}
