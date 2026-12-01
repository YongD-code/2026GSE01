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
        {"raen_city", "라엔", Kind::Adult, CityRaen, "C307", ""},
        {"city_facility", "지하 시설의 입구", Kind::Evidence, CityFacility, "C307", ""}};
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
                                                       {0, 2430, -1120, 160, 90, 146}};
    return buildings;
}
} // namespace StoryLayout
