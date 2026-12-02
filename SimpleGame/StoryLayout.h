#pragma once
#include "Chapter.h"
#include "NpcAppearance.h"
#include "StoryEncounter.h"
#include <array>

namespace StoryLayout
{
constexpr int NpcCount = 8;
inline constexpr WorldPoint SaintSeal = {4215, -1510};
inline constexpr WorldPoint ShrineGate = {1540, 145};
inline constexpr WorldPoint ShrineBell = {1450, 225};
inline constexpr WorldPoint ShrineGuard = {1580, 235};
inline constexpr WorldPoint ShrineFrameA = {1280, 235};
inline constexpr WorldPoint ShrineFrameB = {1660, 330};
inline constexpr WorldPoint ShrineLedger = {1450, 295};
inline constexpr WorldPoint GarMeeting = {1800, 90};
inline constexpr WorldPoint GarPost = {2080, 290};
inline constexpr WorldPoint GarIndex = {2350, 180};
inline constexpr WorldPoint GarExternal = {2350, 20};
inline constexpr WorldPoint GarLedger = {2490, 230};
inline constexpr WorldPoint GarCopy = {2620, 230};
inline constexpr WorldPoint CityGate = {2350, -545};
inline constexpr WorldPoint CitySquare = {2350, -680};
inline constexpr WorldPoint CityGatekeeper = {2320, -610};
inline constexpr WorldPoint CityBaker = {2210, -645};
inline constexpr WorldPoint CityGrain = {2060, -620};
inline constexpr WorldPoint CityOven = {2540, -620};
inline constexpr std::array<WorldPoint, 3> CityEvidence = {{{2120, -840}, {2280, -840}, {2490, -840}}};
inline constexpr WorldPoint CityKnightRelic = {2070, -965};
inline constexpr WorldPoint CityKnight = {2250, -965};
inline constexpr std::array<WorldPoint, 3> CityArchive = {{{2485, -980}, {2610, -980}, {2560, -1145}}};
inline constexpr std::array<WorldPoint, 3> CityAnchors = {{{2095, -1100}, {2220, -1150}, {2485, -1185}}};
inline constexpr WorldPoint CityRaen = {2420, -1195};
inline constexpr WorldPoint CityFacility = {2350, -1215};
inline constexpr WorldPoint LabEntry = {6135, -420};
inline constexpr WorldPoint LabAccess = {6240, -420};
inline constexpr WorldPoint LabOldRecord = {6380, -420};
inline constexpr std::array<WorldPoint, 3> LabResearch = {{{6200, -650}, {6380, -650}, {6530, -650}}};
inline constexpr WorldPoint LabRaen = {6670, -620};
inline constexpr std::array<WorldPoint, 2> LabPipes = {{{6750, -780}, {7080, -780}}};
inline constexpr WorldPoint LabSeparator = {7010, -900};
inline constexpr WorldPoint LabVictim = {6900, -780};
inline constexpr WorldPoint LabSurvivor = {7180, -620};
inline constexpr WorldPoint LabReturnDevice = {6500, -900};
inline constexpr WorldPoint LabReturnRecord = {6370, -920};
inline constexpr WorldPoint LabMemory = {6260, -900};
inline constexpr WorldPoint LabManifest = {7140, -450};
inline constexpr WorldPoint LabPlan = {7290, -450};
inline constexpr WorldPoint LabPowerGate = {7280, -800};
inline constexpr std::array<WorldPoint, 2> LabPowerSeals = {{{6775, -1475}, {7085, -1475}}};
inline constexpr WorldPoint LabEvacuation = {6930, -1380};
inline constexpr WorldPoint LabCore = {6930, -1600};
inline constexpr WorldPoint LabReturnRaen = {6590, -900};
inline constexpr WorldPoint LabSuccessor = {6560, -805};
inline constexpr WorldPoint OperationGate = {2630, -1160};
inline constexpr WorldPoint OperationEntry = {7590, -420};
inline constexpr std::array<WorldPoint, 3> OperationReports = {{{7720, -430}, {7890, -430}, {8070, -430}}};
inline constexpr std::array<WorldPoint, 2> OperationClinic = {{{8200, -470}, {8370, -470}}};
inline constexpr std::array<WorldPoint, 3> OperationDiagram = {{{8200, -650}, {8370, -650}, {8540, -650}}};
inline constexpr std::array<WorldPoint, 3> OperationPipes = {{{7980, -850}, {8150, -850}, {8080, -1010}}};
inline constexpr WorldPoint OperationDefense = {8380, -930};
inline constexpr std::array<WorldPoint, 2> OperationSupport = {{{7750, -1030}, {7900, -1030}}};
inline constexpr WorldPoint OperationSupportReport = {8110, -610};
inline constexpr std::array<WorldPoint, 2> OperationEvidence = {{{8690, -770}, {8790, -680}}};
inline constexpr WorldPoint OperationResponse = {8790, -500};
inline constexpr std::array<WorldPoint, 3> OperationAssembly = {{{7750, -620}, {7930, -620}, {8100, -700}}};
inline constexpr WorldPoint OperationFinalGate = {8820, -1020};
inline constexpr WorldPoint OperationCentral = {9390, -510};
inline constexpr WorldPoint OperationSiblingMark = {9390, -775};
inline constexpr std::array<WorldPoint, 3> FinalAnchors = {{{9390, -775}, {9730, -650}, {9940, -870}}};
inline constexpr WorldPoint FinalEcho = {10020, -650};
inline constexpr std::array<WorldPoint, 3> FinalPlan = {{{10300, -530}, {10460, -550}, {10590, -720}}};
inline constexpr WorldPoint FinalGate = {10680, -950};
inline constexpr WorldPoint FinalNameGate = {10480, -990};
inline constexpr std::array<WorldPoint, 3> FinalNameLinks = {{{11105, -2100}, {11435, -2100}, {11270, -1950}}};
inline constexpr std::array<WorldPoint, 3> FinalPipes = {{{10020, -1020}, {10210, -1020}, {10120, -885}}};
inline constexpr WorldPoint FinalSibling = {10280, -875};
inline constexpr WorldPoint FinalWounded = {10380, -875};
inline constexpr WorldPoint FinalWard = {10470, -800};
inline constexpr WorldPoint FinalSafe = {10260, -425};
inline constexpr WorldPoint FinalAid = {10430, -425};
inline constexpr std::array<WorldPoint, 3> FinalSeals = {{{10190, -2150}, {10790, -2150}, {10490, -1840}}};
inline constexpr WorldPoint FinalCore = {10490, -2200};
inline constexpr WorldPoint FinalRitualCenter = {10490, -1960};
inline constexpr WorldPoint FinalHome = {-220, 20};
inline constexpr WorldPoint FinalHomeSibling = {-325, -65};
inline constexpr WorldPoint FinalHomeRaen = {-70, -65};
inline constexpr WorldPoint FinalHomeSuccessor = {-430, 75};
inline constexpr std::array<WorldPoint, 3> FinalLetters = {{{-260, 135}, {-80, 125}, {95, 135}}};
constexpr double SaintSealInteractRange = 55;

struct OrderGuard
{
    int encounter;
    WorldPoint position;
};

inline constexpr std::array<OrderGuard, 2> OrderGuards = {{
    {StoryEncounter::OrderSwordsman, {2920, 0}},
    {StoryEncounter::OrderArcher, {2820, 35}},
}};

struct NpcSprite
{
    const char* id;
    const wchar_t* path;
    bool reversedSides = false;
};

inline const std::array<NpcSprite, NpcCount>& NpcSprites()
{
    static const std::array<NpcSprite, NpcCount> sprites = {
        {{"sibling", L"Assets/Characters/Story/sibling.png"},
         {"parent", L"Assets/Characters/Story/parent.png"},
         {"merchant", L"Assets/Characters/Story/merchant.png"},
         {"child", L"Assets/Characters/Story/child.png"},
         {"stranger", L"Assets/Characters/Story/stranger.png"},
         {"raen", L"Assets/Characters/Story/raen.png"},
         {"sealer", L"Assets/Characters/Story/sealer.png"},
         {"smith", L"Assets/Characters/Story/smith.png", true}}};
    return sprites;
}

inline int NpcSpriteIndex(const std::string& id)
{
    const std::string identity = id.compare(0, 5, "raen_") == 0 ? "raen" : id;
    const auto& sprites = NpcSprites();
    for (int i = 0; i < NpcCount; ++i)
    {
        if (identity == sprites[i].id)
        {
            return i;
        }
    }
    return -1;
}

enum class Kind
{
    Adult,
    Child,
    Evidence,
    Spirit
};

struct Site
{
    std::string id, name;
    Kind kind;
    WorldPoint position;
    std::string from, until;
    int spriteIndex = NpcSpriteIndex(id);
    NpcAppearance::Definition appearance = NpcAppearance::Story(spriteIndex);
    int spiritSpecies = -1;
};

inline const std::vector<Site>& Sites()
{
    static const std::vector<Site> sites = {
        // Fixed story characters occupy separate doorsteps and work areas.
        // Keep their 62-unit interaction circles apart, including later Raen sites.
        {"sibling", "동생", Kind::Child, {-325, -65}, "P000", "P001"},
        {"parent", "부모", Kind::Adult, {-175, -65}, "P000", ""},
        {"merchant", "잡화상", Kind::Adult, {210, -80}, "P000", ""},
        {"child", "마을 아이", Kind::Child, {-100, 90}, "P000", ""},
        {"mark", "둘만의 길 표시", Kind::Evidence, {100, 90}, "P000", ""},
        {"belonging", "동생의 소지품", Kind::Evidence, {440, 0}, "P001", ""},
        {"cart", "버려진 수레", Kind::Evidence, {740, 75}, "P000", ""},
        {"stranger", "돌아가지 못한 사람", Kind::Adult, {1030, 0}, "P001", "P003_TRIAL"},
        {"raen_gate", "라엔", Kind::Adult, {1000, -45}, "P004", "P008_VILLAGER"},
        {"grave", "이름 없는 묘비", Kind::Evidence, {1140, 80}, "P000", ""},
        {"seal", "봉인 흔적", Kind::Evidence, {1320, 70}, "P000", ""},
        {"room", "동생의 물건 상자", Kind::Evidence, {-260, -65}, "P000", ""},
        {"raen_home", "라엔", Kind::Adult, {-365, -40}, "P008_VILLAGER", "C100"},
        {"sealer", "봉인사", Kind::Adult, {-300, 45}, "P000", ""},
        {"smith", "대장장이", Kind::Adult, {465, -85}, "P000", ""},
        {"raen_hub", "라엔", Kind::Adult, {280, 105}, "C100", "C102"},
        {"field_record", "봉인 기록대", Kind::Evidence, {1690, 70}, "P000", ""},
        {"cell", "감금실의 결박", Kind::Evidence, {1980, -55}, "P000", ""},
        {"ledger", "운송 장부", Kind::Evidence, {2570, 70}, "P000", ""},
        {"relic", "검은 성유물", Kind::Evidence, {3290, 65}, "C108", ""},
        {"raen_chapel", "라엔", Kind::Adult, {3320, 0}, "C109_RELIC", "C200"},
        {"order_barricade", "성흔회 봉쇄선", Kind::Evidence, {3005, 86}, "C200", "C201_RAEN"},
        {"raen_exit", "라엔", Kind::Adult, {2640, 108}, "C201_RAEN", "C300"},
        {"exit_ledger", "운송 장부 사본", Kind::Evidence, {2510, 148}, "C201_LEDGER", ""},
        {"warehouse_manifest",
         "운송 표식이 찍힌 화물",
         Kind::Evidence,
         {2250, -82},
         "C202_MARK",
         ""},
        {"order_seal_fragment", "부서진 성흔 봉인", Kind::Evidence, {2060, 100}, "C202_SEAL", ""},
        {"shrine_gate", "숲 사당의 종 문양", Kind::Evidence, ShrineGate, "C203_APPROACH", ""},
        {"shrine_frame_a", "서쪽 포획 봉인틀", Kind::Evidence, ShrineFrameA, "C203", ""},
        {"shrine_frame_b", "동쪽 포획 봉인틀", Kind::Evidence, ShrineFrameB, "C203", ""},
        {"shrine_ledger",
         "종 받침의 운송 인계표",
         Kind::Evidence,
         ShrineLedger,
         "C203_APPROACH",
         ""},
        {"shrine_order",
         "성흔회 연락병",
         Kind::Adult,
         {1680, 210},
         "C203_RESULT",
         "",
         6,
         {{{0, 6, 3, 6}}, 1.f}},
        {"gar_meeting",
         "성흔기사 가르",
         Kind::Adult,
         GarMeeting,
         "C204",
         "C205",
         6,
         {{{1, 5, 3, 6}}, 1.2f}},
        {"gar_court", "성흔회 결투장", Kind::Evidence, {1850, 290}, "C204", ""},
        {"gar_post",
         "성흔기사 가르",
         Kind::Adult,
         GarPost,
         "C206",
         "C207",
         6,
         {{{1, 5, 3, 6}}, 1.2f}},
        {"gar_index", "전초 기록소 · 인계 색인", Kind::Evidence, GarIndex, "C207", ""},
        {"gar_external", "외부 인계실 · 사본", Kind::Evidence, GarExternal, "C207", ""},
        {"gar_ledger", "수도원 운송 대조대", Kind::Evidence, GarLedger, "C207", ""},
        {"gar_copy", "도시행 운송대장", Kind::Evidence, GarCopy, "C207", ""},
        {"gar_after",
         "성흔기사 가르",
         Kind::Adult,
         {2440, 60},
         "C207",
         "C208",
         6,
         {{{1, 5, 3, 6}}, 1.2f}},
        {"city_gate", "죽은 자의 도시 성문", Kind::Evidence, CityGate, "C208", ""},
        {"city_gatekeeper", "피난처 문지기", Kind::Adult, CityGatekeeper, "C300", "", 6,
         {{{1, 2, 5, 1}}, 1.f}},
        {"city_baker", "빵 굽는 주령", Kind::Spirit, CityBaker, "C300", "", -1, {},
         SpiritCatalog::Forgotten},
        {"city_refugee", "피난민", Kind::Adult, {2460, -630}, "C300", "", 1,
         {{{0, 3, 4, 2}}, .93f}},
        {"city_lantern", "등불을 지키는 주령", Kind::Spirit, {2615, -875}, "C300", "", -1, {},
         SpiritCatalog::Pilgrim},
        {"city_grain", "곡물 자루", Kind::Evidence, CityGrain, "C301", "C302"},
        {"city_oven", "부서진 화덕 손잡이", Kind::Evidence, CityOven, "C301", "C302"},
        {"city_arrivals", "피난처 도착 장부", Kind::Evidence, CityEvidence[0], "C302", ""},
        {"city_room", "묵었던 객실의 손수건", Kind::Evidence, CityEvidence[1], "C302", ""},
        {"city_mark", "둘만 아는 길 표시", Kind::Evidence, CityEvidence[2], "C302", ""},
        {"city_insignia", "기사의 휘장", Kind::Evidence, CityKnightRelic, "C303", "C304"},
        {"city_knight", "통곡하는 기사", Kind::Spirit, CityKnight, "C303", "C304", -1, {},
         SpiritCatalog::Skeleton},
        {"city_disaster", "백 년 전 참사 기록", Kind::Evidence, CityArchive[0], "C304", ""},
        {"city_portrait", "라엔을 닮은 옛 초상", Kind::Evidence, CityArchive[1], "C304", ""},
        {"city_manifest", "최근 실험 운송 문서", Kind::Evidence, CityArchive[2], "C304", ""},
        {"city_anchor_a", "기억의 고정점 · 화덕", Kind::Evidence, CityAnchors[0], "C305", ""},
        {"city_anchor_b", "기억의 고정점 · 기사", Kind::Evidence, CityAnchors[1], "C305", ""},
        {"city_anchor_c", "기억의 고정점 · 길 표시", Kind::Evidence, CityAnchors[2], "C305", ""},
        {"raen_city", "라엔", Kind::Adult, CityRaen, "C307", "C400"},
        {"city_facility", "지하 시설의 입구", Kind::Evidence, CityFacility, "C307", ""},
        {"lab_exit", "도시행 귀환문", Kind::Evidence, LabEntry, "C400", ""},
        {"lab_access", "지하 출입 장치", Kind::Evidence, LabAccess, "C400", ""},
        {"lab_old_record", "본래의 연구 기록", Kind::Evidence, LabOldRecord, "C400", ""},
        {"lab_creation", "라엔의 생성 기록", Kind::Evidence, LabResearch[0], "C401", ""},
        {"lab_body_plan", "인공 육체 도면", Kind::Evidence, LabResearch[1], "C401", ""},
        {"lab_occupation", "마자크의 점거 기록", Kind::Evidence, LabResearch[2], "C401", ""},
        {"raen_lab", "라엔", Kind::Adult, LabRaen, "C401", "C406"},
        {"lab_pipe_a", "서쪽 주입 관로", Kind::Evidence, LabPipes[0], "C402_RESCUE", ""},
        {"lab_pipe_b", "동쪽 주입 관로", Kind::Evidence, LabPipes[1], "C402_RESCUE", ""},
        {"lab_separator", "외부 주력 분리기", Kind::Evidence, LabSeparator, "C402_RESCUE", ""},
        {"lab_victim", "변이 중인 피해자", Kind::Spirit, LabVictim, "C402_RESCUE", "C402_RETURN", -1, {},
         SpiritCatalog::Forgotten},
        {"lab_survivor", "구출된 피해자", Kind::Adult, LabSurvivor, "C402_RESCUE", "", 1,
         {{{0, 4, 2, 0}}, .95f}},
        {"lab_return_device", "자아 귀환 장치", Kind::Evidence, LabReturnDevice, "C402_RETURN", ""},
        {"lab_return_record", "귀환 시험 기록", Kind::Evidence, LabReturnRecord, "C402_RETURN", ""},
        {"lab_memory", "분리된 옛 기억 조각", Kind::Evidence, LabMemory, "C403", "C403_ROUTE"},
        {"lab_manifest", "최종 인계 기록", Kind::Evidence, LabManifest, "C403_ROUTE", ""},
        {"lab_seven_plan", "칠흔 도면", Kind::Evidence, LabPlan, "C403_ROUTE", ""},
        {"lab_power_a", "서쪽 동력 봉쇄 장치", Kind::Evidence, LabPowerSeals[0], "C404", "C406"},
        {"lab_power_b", "동쪽 동력 봉쇄 장치", Kind::Evidence, LabPowerSeals[1], "C404", "C406"},
        {"lab_evacuation", "피해자 대피 결계", Kind::Evidence, LabEvacuation, "C405", "C406"},
        {"lab_core", "드러난 동력 핵", Kind::Evidence, LabCore, "C405", "C406"},
        {"raen_return", "라엔", Kind::Adult, LabReturnRaen, "C406", ""},
        {"lab_successor", "새 전승자", Kind::Adult, LabSuccessor, "C407", "", 4,
         {{{1, 3, 1, 2}}, 1.04f}},
        {"op_gate", "성흔회 작전 거점 통로", Kind::Evidence, OperationGate, "C500", ""},
        {"op_exit", "도시행 귀환문", Kind::Evidence, OperationEntry, "C500", ""},
        {"op_messenger", "성흔회 전령", Kind::Adult, OperationReports[0], "C500", "", 4, {{{0, 3, 2, 1}}, .98f}},
        {"op_letters", "마을의 편지", Kind::Evidence, OperationReports[1], "C500", ""},
        {"op_anomaly", "겹쳐진 거리의 흔적", Kind::Evidence, OperationReports[2], "C500", ""},
        {"op_medic", "임시 진료소 의무관", Kind::Adult, OperationClinic[0], "C501", "", 1, {{{1, 2, 0, 2}}, .98f}},
        {"op_clinic_record", "변이 피해자 구조 기록", Kind::Evidence, OperationClinic[1], "C501", ""},
        {"op_diagram_a", "칠흔 도면 · 전쟁과 배신", Kind::Evidence, OperationDiagram[0], "C502", ""},
        {"op_diagram_b", "칠흔 도면 · 기아와 질병", Kind::Evidence, OperationDiagram[1], "C502", ""},
        {"op_diagram_c", "칠흔 도면 · 신앙 사랑 죽음", Kind::Evidence, OperationDiagram[2], "C502", ""},
        {"op_pipe_a", "기아 주입 매개관", Kind::Evidence, OperationPipes[0], "C503_SEVER", ""},
        {"op_pipe_b", "질병 주입 매개관", Kind::Evidence, OperationPipes[1], "C503_SEVER", ""},
        {"op_separate", "주입 분리기", Kind::Evidence, OperationPipes[2], "C503_SEVER", ""},
        {"op_defense", "역류 방어 결계", Kind::Evidence, OperationDefense, "C503_DEFEND", ""},
        {"op_support_person", "고립된 주민", Kind::Adult, OperationSupport[0], "C503_SUPPORT", "C504", 1, {{{1, 4, 2, 0}}, .95f}},
        {"op_support_relay", "잔류 주력 장치", Kind::Evidence, OperationSupport[1], "C503_SUPPORT", ""},
        {"op_support_report", "작전 지원 기록", Kind::Evidence, OperationSupportReport, "C503_SUPPORT", ""},
        {"op_evidence_a", "실험 기록 · 수용 체질", Kind::Evidence, OperationEvidence[0], "C505", ""},
        {"op_evidence_b", "실험 기록 · 이름의 의식", Kind::Evidence, OperationEvidence[1], "C505", ""},
        {"op_response", "마자크의 잔류 통신", Kind::Evidence, OperationResponse, "C505", ""},
        {"op_transport", "구조대 운반 담당", Kind::Adult, OperationAssembly[0], "C506", "", 4, {{{2, 2, 1, 0}}, 1.04f}},
        {"op_ward", "구조대 결계 담당", Kind::Adult, OperationAssembly[1], "C506", "", 6, {{{0, 3, 0, 2}}, 1.f}},
        {"op_aid", "구조대 의무 담당", Kind::Adult, OperationAssembly[2], "C506", "", 1, {{{1, 2, 0, 2}}, .98f}},
        {"op_gar", "성흔기사 가르", Kind::Adult, {7640, -730}, "C506", "", 4, {{{0, 2, 4, 1}}, 1.08f}},
        {"op_baker", "빵 굽는 주령", Kind::Spirit, {7920, -740}, "C506", "", -1, {}, SpiritCatalog::Forgotten},
        {"op_survivor", "구출된 피해자", Kind::Adult, {8200, -785}, "C506", "", 1, {{{0, 4, 2, 0}}, .95f}},
        {"op_final_gate", "중앙 통로 개방 장치", Kind::Evidence, OperationFinalGate, "C507", ""},
        {"op_central_return", "작전 거점 귀환문", Kind::Evidence, OperationCentral, "C507", ""},
        {"op_sibling_mark", "둘만의 길 표시", Kind::Evidence, OperationSiblingMark, "C507", "C600"},
        {"final_anchor_a", "묘역의 기억 고정점", Kind::Evidence, FinalAnchors[0], "C600", ""},
        {"final_anchor_b", "수도원의 기억 고정점", Kind::Evidence, FinalAnchors[1], "C600", ""},
        {"final_anchor_c", "도시의 기억 고정점", Kind::Evidence, FinalAnchors[2], "C600", ""},
        {"final_echo", "마지막 메아리", Kind::Spirit, FinalEcho, "C601", "C602", -1, {}, SpiritCatalog::Forgotten},
        {"raen_final", "라엔", Kind::Adult, FinalPlan[0], "C602", "C605_RESCUE"},
        {"final_plan", "귀환 장치 표식 도면", Kind::Evidence, FinalPlan[1], "C602", ""},
        {"final_ward_plan", "구조대 결계 담당", Kind::Adult, FinalPlan[2], "C602", "", 6, {{{0, 3, 0, 2}}, 1.f}},
        {"final_name_a", "이름의 은폐 매개", Kind::Evidence, FinalNameLinks[0], "C604", "C605"},
        {"final_name_b", "피의 은폐 매개", Kind::Evidence, FinalNameLinks[1], "C604", "C605"},
        {"final_name_c", "물건의 은폐 매개", Kind::Evidence, FinalNameLinks[2], "C604", "C605"},
        {"final_pipe_a", "서쪽 주입 관로", Kind::Evidence, FinalPipes[0], "C605", ""},
        {"final_pipe_b", "동쪽 주입 관로", Kind::Evidence, FinalPipes[1], "C605", ""},
        {"final_separator", "외부 주력 분리 장치", Kind::Evidence, FinalPipes[2], "C605", ""},
        {"final_sibling", "동생", Kind::Child, FinalSibling, "C605", "E002", 0},
        {"raen_rescued", "라엔", Kind::Adult, FinalWounded, "C605_RESCUE", "E002"},
        {"final_ward", "구조대 결계 담당", Kind::Adult, FinalWard, "C605_RESCUE", "", 6, {{{0, 3, 0, 2}}, 1.f}},
        {"final_transport", "구조대 운반 담당", Kind::Adult, {10205, -790}, "C605_RESCUE", "E002", 4, {{{2, 2, 1, 0}}, 1.04f}},
        {"final_safe", "구조대 안전선", Kind::Evidence, FinalSafe, "C605_RESCUE", ""},
        {"final_aid", "구조대 의무 담당", Kind::Adult, FinalAid, "C605_RESCUE", "", 1, {{{1, 2, 0, 2}}, .98f}},
        {"final_seal_a", "첫 번째 칠흔 봉인", Kind::Evidence, FinalSeals[0], "C607", "C608"},
        {"final_seal_b", "두 번째 칠흔 봉인", Kind::Evidence, FinalSeals[1], "C607", "C608"},
        {"final_seal_c", "세 번째 칠흔 봉인", Kind::Evidence, FinalSeals[2], "C607", "C608"},
        {"final_core", "만인의 저주 · 핵", Kind::Evidence, FinalCore, "C608", "E001"},
        {"raen_epilogue", "라엔", Kind::Adult, FinalHomeRaen, "E002", ""},
        {"final_letter_a", "주민의 편지", Kind::Evidence, FinalLetters[0], "E004", ""},
        {"final_letter_b", "도시와 사당의 편지", Kind::Evidence, FinalLetters[1], "E004", ""},
        {"final_letter_c", "성흔회의 마지막 보고", Kind::Evidence, FinalLetters[2], "E004", ""}};
    return sites;
}

inline bool Visible(const Site& site, const Chapter& chapter)
{
    return chapter.step >= chapter.Index(site.from) &&
           (site.until.empty() || chapter.step < chapter.Index(site.until));
}

inline float PersonHeight(const Site& site)
{
    if (site.kind == Kind::Spirit)
        return SpiritCatalog::Get(site.spiritSpecies).size;
    if (site.id == "smith")
    {
        return 64.f;
    }
    if (site.id == "merchant")
    {
        return 80.f;
    }
    return 78.f * site.appearance.scale;
}

inline const std::vector<WorldObject>& Buildings()
{
    static const std::vector<WorldObject> buildings = {{0, 140, -220, 115, 100, 85},
                                                       {0, 650, -180, 95, 75, 70},
                                                       {0, 940, -240, 130, 110, 105},
                                                       {2, 970, 70, 22, 22, 70},
                                                       {2, 1080, 70, 22, 22, 70},
                                                       {0, 1570, -230, 130, 110, 100},
                                                       {0, 1900, -230, 165, 130, 115},
                                                       {0, 2200, -240, 155, 110, 100},
                                                       {0, 2440, -260, 200, 130, 125},
                                                       {0, 2740, -260, 185, 125, 125},
                                                       {0, 3060, -300, 260, 150, 160},
                                                       {2, 3090, 95, 24, 24, 80},
                                                       {2, 3350, 95, 24, 24, 80},
                                                       {0, 1380, 350, 140, 42, 115},
                                                       {0, 2360, 300, 180, 110, 114},
                                                       {0, 2110, -790, 155, 105, 136},
                                                       {0, 2430, -790, 155, 105, 136},
                                                       {0, 2015, -795, 80, 105, 91},
                                                       {0, 2600, -795, 58, 105, 94},
                                                       {0, 2015, -1050, 130, 65, 99},
                                                       {0, 2430, -1120, 160, 90, 146},
                                                       {2, 6100, -1080, 30, 36, 102},
                                                       {2, 7350, -1080, 30, 36, 102},
                                                       {2, 6100, -361, 30, 24, 100},
                                                       {2, 7350, -361, 30, 24, 100},
                                                       {2, 6600, -1100, 32, 35, 108},
                                                       {0, 8140, -385, 130, 50, 88},
                                                       {0, 8320, -385, 130, 50, 88},
                                                       {2, 7510, -1080, 35, 28, 102},
                                                       {2, 8840, -1090, 35, 28, 102},
                                                       {2, 7510, -355, 35, 22, 96},
                                                       {2, 8840, -355, 35, 22, 96},
                                                       {2, 9230, -1010, 40, 40, 105},
                                                       {0, 9520, -1070, 110, 70, 96},
                                                       {0, 9790, -500, 105, 75, 96},
                                                       {2, 9980, -1120, 34, 30, 112},
                                                       {2, 10830, -1100, 30, 30, 115},
                                                       {0, 10610, -460, 130, 92, 88}};
    return buildings;
}
} // namespace StoryLayout
