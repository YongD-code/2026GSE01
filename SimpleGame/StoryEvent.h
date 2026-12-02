#pragma once
#include "World.h"
#include <string>

// The first authored encounter occupies a reserved clearing north of the story road.
// Coordinates stay independent of quest row indices and serialized quest IDs.
namespace CemeteryRoom
{
inline WorldObject Bounds()
{
    return World::CemeteryBounds();
}

inline WorldPoint Gate()
{
    const auto b = Bounds();
    return {b.x + 120, b.y + b.d};
}

inline WorldPoint Entry()
{
    const auto gate = Gate();
    return {gate.x, gate.y - 70};
}

inline WorldPoint Outside()
{
    const auto gate = Gate();
    return {gate.x, gate.y + 70};
}

inline WorldPoint Boss()
{
    const auto b = Bounds();
    return {b.x + b.w * .60, b.y + b.d * .38};
}

inline WorldPoint Seal()
{
    const auto b = Bounds();
    return {b.x + b.w - 130, b.y + 42};
}

inline WorldObject GateFootprint()
{
    const auto gate = Gate();
    return {0, gate.x - 56, gate.y - 4, 112, 8, 84};
}

inline bool Contains(WorldPoint p, double margin = 0)
{
    const auto b = Bounds();
    return p.x >= b.x - margin && p.x <= b.x + b.w + margin && p.y >= b.y - margin &&
           p.y <= b.y + b.d + margin;
}

inline const std::vector<WorldObject>& Scenery()
{
    static const std::vector<WorldObject> objects = []
    {
        const auto b = Bounds();
        const auto gate = GateFootprint();
        return std::vector<WorldObject>{
            {0, b.x - 8, b.y - 8, 8, b.d + 16, 65},
            {0, b.x, b.y - 8, b.w, 8, 82},
            {0, b.x + b.w, b.y - 8, 8, b.d + 16, 65},
            {0, b.x, gate.y, gate.x - b.x, 8, 46},
            {0, gate.x + gate.w, gate.y, b.x + b.w - gate.x - gate.w, 8, 46},
            {1, gate.x - 8, gate.y - 8, 8, 22, 82},
            {1, gate.x + gate.w, gate.y - 8, 8, 22, 82},
            // Small edge decorations have no gameplay collision.
            {2, b.x + 80, b.y + 8, 18, 16, 30},
            {2, b.x + 140, b.y + 8, 18, 16, 36},
            {2, b.x + b.w - 64, b.y + 8, 18, 16, 32}};
    }();
    return objects;
}

inline bool Blocked(WorldPoint p, bool gateClosed)
{
    if (!Contains(p, 30))
    {
        return false;
    }
    for (const auto& o : Scenery())
    {
        if (o.kind == 2)
        {
            continue;
        }
        if (p.x > o.x - 12 && p.x < o.x + o.w + 12 && p.y > o.y - 12 && p.y < o.y + o.d + 12)
        {
            return true;
        }
    }
    const auto gate = GateFootprint();
    return gateClosed && p.x > gate.x - 12 && p.x < gate.x + gate.w + 12 && p.y > gate.y - 20 &&
           p.y < gate.y + gate.d + 16;
}
} // namespace CemeteryRoom

namespace GarCourt
{
inline constexpr WorldObject Bounds = {0, 1850, 150, 460, 280, 0};
inline constexpr WorldPoint Gate = {1850, 290};
inline constexpr WorldPoint Outside = {1770, 290};
inline constexpr WorldPoint Entry = {1940, 290};
inline constexpr WorldPoint Boss = {2190, 290};

inline bool Contains(WorldPoint p, double margin = 0)
{
    return p.x >= Bounds.x - margin && p.x <= Bounds.x + Bounds.w + margin &&
           p.y >= Bounds.y - margin && p.y <= Bounds.y + Bounds.d + margin;
}

inline bool Barrier(WorldPoint p)
{
    return Contains(p, 12) && !Contains(p, -12);
}
} // namespace GarCourt

namespace StoryRoom
{
struct Definition
{
    int encounter, slot;
    const char* quest;
    const char* name;
    const char* entrance;
    const char* victory;
    WorldPoint outside;
};

inline const std::array<Definition, World::BossRoomCount>& Rooms()
{
    static const std::array<Definition, World::BossRoomCount> rooms = {
        {{9,
          0,
          "C102",
          "순례자의 방황길",
          "길을 잃은 순례자가 낡은 사당을 떠돌고 있다.",
          "방황하던 순례자의 잔영이 남았다. F로 봉인하거나 길을 나서자.",
          {1650, 0}},
         {11,
          1,
          "C104",
          "결박의 감금실",
          "벽의 쇠사슬이 끊어지며 결박된 순례자가 일어난다.",
          "결박의 힘이 풀렸다. 이제 수도원 외곽으로 나아갈 수 있다.",
          {2080, 0}},
         {2,
          2,
          "C105",
          "수도원의 수호전당",
          "수호자가 오래된 수도원의 출입을 막아선다.",
          "수호자의 봉쇄가 풀렸다. 다음 안뜰로 갈 길이 열린다.",
          {2240, 0}},
         {10,
          3,
          "C106",
          "기도의 안뜰",
          "응답 없는 기도 속에서 희귀한 기도하는 손이 깨어난다.",
          "희귀한 잔영이 남았다. 봉인권을 준비해 가까이서 포획할 수 있다.",
          {2520, 0}},
         {3,
          4,
          "C107",
          "눈먼 수도사의 내전",
          "눈을 봉한 수도사가 감춰진 힘을 감지한다.",
          "수도사를 쓰러뜨렸다. 고급 봉인권으로 성자를 봉인할 준비를 하자.",
          {2800, 0}},
         {4,
          5,
          "C108",
          "기도하지 않는 성자의 예배당",
          "검은 종이 울리며 성자의 의식이 시작된다.",
          "기도가 멎고 성자의 잔영이 드러났다. 고급 봉인권으로 포획할 수 있다.",
          {3200, 0}},
         {15,
          6,
          "C202",
          "성흔회의 봉인진",
          "성흔회 봉인사가 금빛 봉인진을 펼친다.",
          "봉인사가 전투불능이 되었다. 밖에 남은 봉인 조각을 조사하자.",
          {2095, 115}},
         {StoryEncounter::MirrorFaces, 7, "C306", "거울 회랑",
          "거울마다 도시의 얼굴이 비친다. 뒤틀린 기억이 모습을 바꾸며 걸어 나온다.",
          "환영이 깨지고 기억의 핵이 남았다. 라엔에게 보여주기 위해 귀환문으로 돌아가자.",
          {2350, -1165}},
         {StoryEncounter::FailedHeir, 8, "C402", "실패 계승실",
          "버려진 훈련 기록에서 실패 계승체가 일어난다.",
          "계승체의 움직임이 멎었다. 대피실의 환자에게 접근할 수 있다.",
          {6800, -600}},
         {StoryEncounter::MemoryKing, 9, "C404", "칠흔 동력실",
          "동력관이 맥박을 치며 기억을 먹는 왕을 지탱한다. 두 봉쇄 장치를 끊어라.",
          "대피가 완료되었다. 남은 동력 핵을 파괴해야 한다.",
          {7280, -800}},
         {StoryEncounter::WarRelay, 10, "C503", "전쟁·배신 중계 전당",
          "두 흔적의 공격 책임자가 중앙으로 주력을 보내고 있다. 책임자를 격파해 연결을 끊어라.",
          "전쟁과 배신의 신호가 끊겼다. 다음 중계소로 향하자.",
          {7770, -850}},
         {StoryEncounter::RemoteAvatar, 11, "C504", "중앙 관측실",
          "마자크가 매개 주령의 모습으로 나타났다. 그의 본체는 이곳에 없다.",
          "원격 매개체가 무너졌다. 마자크의 육체는 여전히 중앙에 있다.",
          {8650, -950}},
         {StoryEncounter::Mazak, 12, "C603", "칠흔 중앙 의식장",
          "마자크가 주령의 힘과 봉인술을 사용한다. 동생이 있는 의식실의 방어막을 끊어라.",
          "마자크가 물러섰다. 이름을 삼킨 자가 숨어 있는 의식실이 열렸다.",
          {10680, -950}},
         {StoryEncounter::NameEater, 13, "C604", "이름의 은폐 의식실",
          "이름과 피와 물건에 얽힌 세 매개가 기억을 가리고 있다. 연결부터 끊어라.",
          "은폐 매개가 사라졌다. 이제 피해자들의 이름을 다시 기억할 수 있다.",
          {10480, -990}}}};
    return rooms;
}

inline const Definition* ForEncounter(int id)
{
    if (id == StoryEncounter::FinalCurse)
    {
        // The transformed foe uses the same central chamber, not a second copy of the room.
        static const Definition finalRoom = {StoryEncounter::FinalCurse, 12, "C607", "칠흔 중앙 의식장 · 만인의 저주",
            "마자크가 중앙의 주력을 자기 몸에 주입했다. 세 봉인을 끊고 일곱 패턴을 견뎌라.",
            "칠흔의 핵이 무너졌다. 동생과 라엔은 안전하다.", {10680, -950}};
        return &finalRoom;
    }
    for (const auto& room : Rooms())
        if (room.encounter == id)
            return &room;
    return nullptr;
}

inline const Definition* ForQuest(const std::string& id)
{
    for (const auto& room : Rooms())
        if (id == room.quest)
            return &room;
    return nullptr;
}

inline WorldObject Bounds(const Definition& room)
{
    return World::BossRoomBounds(room.slot);
}

inline bool Contains(const Definition& room, WorldPoint p, double margin = 0)
{
    const auto b = Bounds(room);
    return p.x >= b.x - margin && p.x <= b.x + b.w + margin && p.y >= b.y - margin &&
           p.y <= b.y + b.d + margin;
}

inline const Definition* At(WorldPoint p, double margin = 0)
{
    if (!World::BossRoomReserved(p, margin))
        return nullptr;
    for (const auto& room : Rooms())
        if (Contains(room, p, margin))
            return &room;
    return nullptr;
}

inline bool Barrier(WorldPoint p)
{
    const auto* room = At(p, 12);
    return room && !Contains(*room, p, -12);
}

inline WorldPoint Entry(const Definition& room)
{
    const auto b = Bounds(room);
    return {b.x + b.w * .5, b.y + b.d - 82};
}

inline WorldPoint Boss(const Definition& room)
{
    const auto b = Bounds(room);
    return {b.x + b.w * .5, b.y + 130};
}

inline WorldPoint Seal(const Definition& room)
{
    const auto b = Bounds(room);
    return {b.x + 115, b.y + 190};
}
} // namespace StoryRoom
