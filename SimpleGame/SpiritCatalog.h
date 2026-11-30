#pragma once
#include <array>

// Stable species IDs are persisted in saves. Append new species; never reorder existing rows.
namespace SpiritCatalog
{
enum Species
{
    Forgotten,
    Pilgrim,
    Hands,
    Saint,
    Eater,
    Stag,
    Hound,
    Skeleton,
    Count
};

constexpr int StagSkills = 5;
constexpr int EaterSkills = 6;
constexpr int SkeletonSkills = 7;
constexpr int SkillSetCount = 8;

inline int Skills(int species)
{
    switch (species)
    {
    case Stag: return StagSkills;
    case Eater: return EaterSkills;
    case Skeleton: return SkeletonSkills;
    case Hound: return 2;
    default: return species >= Forgotten && species <= Saint ? species + 1 : 1;
    }
}

enum class AttackStyle
{
    Bolt,
    Sweep,
    Strike,
    Judgment,
    Devour,
    Thorn,
    Claw
};

struct CombatProfile
{
    AttackStyle attack;
    float power, damageTaken, speed, reach, interval;
    int targets;
    float facingDot;
    const char* role;
    const char* basic;
    const char* passive;
};

// Damage and speed are relative to the controlled spirit baseline. Reach is in world units.
inline const CombatProfile& Combat(int species)
{
    static const std::array<CombatProfile, Count> profiles = {{
        {AttackStyle::Bolt, 1.05f, 1.18f, 1.05f, 390.f, .82f, 1, 1.f,
         "원거리 마법사", "혼령탄 · 긴 사거리의 단일 투사체",
         "잔류 공포 · 기본 공격 3회 적중 시 짧게 속박(보스는 둔화)"},
        {AttackStyle::Sweep, 1.13f, .9f, 1.15f, 105.f, .75f, 3, .32f,
         "근접 전사", "화염 베기 · 전방 최대 3체",
         "연옥의 검 · 연속 적중 3번째 공격 피해 45% 증가"},
        {AttackStyle::Strike, .82f, .65f, .86f, 95.f, .95f, 3, .12f,
         "수호 탱커", "수호의 타격 · 넓은 전방 최대 3체",
         "수호 반격 · 피격당 1중첩(최대 3), 다음 적중 타격에 중첩당 22% 추가 피해"},
        {AttackStyle::Judgment, 1.25f, .88f, .9f, 345.f, .98f, 1, 1.f,
         "광역 마법사", "심판탄 · 성광으로 표식을 새기는 원거리 공격",
         "심판의 각인 · 같은 적에게 3번째 기본 공격 적중 시 피해 50% 증가"},
        {AttackStyle::Devour, 1.25f, .92f, 1.02f, 112.f, .83f, 2, .38f,
         "흡수 전사", "원혼 포식 · 전방 최대 2체",
         "갈증 · 실제로 준 피해의 15%를 체력으로 회복(타격별 상한 적용)"},
        {AttackStyle::Thorn, .85f, .9f, 1.30f, 325.f, .8f, 1, 1.f,
         "지원형", "가시 씨앗 · 자연 주력의 원거리 공격",
         "개화의 축복 · 술식 발동 시 2초간 회복 영역 생성(범위 110)"},
        {AttackStyle::Bolt, 1.f, 1.f, 1.f, 300.f, .85f, 1, 1.f,
         "일반 주령", "기존 주력탄", "고유 패시브 없음"},
        {AttackStyle::Claw, 1.10f, 1.22f, 1.26f, 82.f, .58f, 1, .55f,
         "암살자", "백골 참격 · 짧고 빠른 단일 근접 공격",
         "사각 추적 · 적이 바라보는 방향의 후방에서 기본 공격 시 피해 50% 증가"}
    }};
    return profiles[species >= 0 && species < Count ? species : Forgotten];
}

inline bool Melee(int species)
{
    const auto style = Combat(species).attack;
    return style == AttackStyle::Sweep || style == AttackStyle::Strike ||
           style == AttackStyle::Devour || style == AttackStyle::Claw;
}

struct Definition
{
    const char* name;
    const char* story;
    const wchar_t* sprite;
    float health;
    float size;
    int motion;
    const wchar_t* model;
    int combatType, skillSpecies;
    bool passive;
    int gait; // 0: hover, 1: biped, 2: quadruped.
    const char* disposition;
    bool bossOnly = false;
};

inline const Definition& Get(int species)
{
    static const std::array<Definition, Count> definitions = {
        {{"남겨진 자",
          "눈 오는 공동묘지에서 돌아오지 않는 부모를 기다리던 아이.",
          L"Assets/Spirits/ash_lantern_4dir.png",
          48,
          72,
          0,
          L"Assets/Spirits/Runtime/forgotten.meshbin",
          0,
          Forgotten,
          false,
          0,
          "gentle"},
         {"목 없는 순례자",
          "목적지를 잃은 채 수도원으로 향하는 순례자의 기억.",
          L"Assets/Spirits/mourning_bell_4dir.png",
          58,
          72,
          1,
          L"Assets/Spirits/Runtime/pilgrim.meshbin",
          1,
          Pilgrim,
          false,
          0,
          "ambivalent"},
         {"기도하는 손",
          "응답 없는 기도가 모여 누군가를 지키려는 손이 되었다.",
          L"Assets/Spirits/briar_fox_4dir.png",
          68,
          67,
          2,
          L"Assets/Spirits/Runtime/hands.meshbin",
          2,
          Hands,
          false,
          2,
          "gentle"},
         {"기도하지 않는 성자",
          "인간의 실험으로 훼손된 신앙의 주령. 빼앗긴 기도 대신 종소리로 침입자를 심판한다.",
          L"Assets/Spirits/unpraying_saint_4dir.png",
          125,
          88,
          -1,
          L"Assets/Spirits/Runtime/saint.meshbin",
          3,
          Saint,
          false,
          0,
          "dangerous",
          true},
         {"울음 먹는 자",
          "길 잃은 이의 울음을 삼키며 해진 가면 뒤에서 눈물을 흘리는 주령.",
          L"Assets/Spirits/Models/eater.png",
          85,
          86,
          -1,
          L"Assets/Spirits/Runtime/eater.meshbin",
          0,
          Eater,
          false,
          1,
          "dangerous",
          true},
         {"길지기 사슴",
          "가지뿔에 작은 방울과 기원 천을 매달고 잊힌 길목을 지키는 선한 주령.",
          L"Assets/Spirits/Models/stag.png",
          64,
          80,
          -1,
          L"Assets/Spirits/Runtime/stag.meshbin",
          0,
          Stag,
          true,
          2,
          "gentle"},
         {"재 먹는 들개",
          "타버린 기억의 재를 먹고 붉은 균열을 드러내며 달려드는 주령.",
          L"Assets/Spirits/Models/hound.png",
          62,
          67,
          2,
          L"Assets/Spirits/Runtime/hound.meshbin",
          0,
          Pilgrim,
          false,
          2,
          "dangerous"},
         {"해골형 주령",
          "해진 부적만 붙든 채 뼈마디를 끌고 다니며 긴 팔을 휘두르는 주령.",
          L"Assets/Spirits/Models/skeleton.png",
          72,
          86,
          -1,
          L"Assets/Spirits/Runtime/skeleton.meshbin",
          0,
          Skeleton,
          false,
          1,
          "dangerous"}}};
    return definitions[species >= 0 && species < Count ? species : Forgotten];
}
} // namespace SpiritCatalog
