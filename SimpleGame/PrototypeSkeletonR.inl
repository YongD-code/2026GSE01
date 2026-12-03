void StartSkeletonR(SkillEffect& effect)
{
    using namespace SkeletonSkill::Realm;
    effect.position = effect.origin;
    effect.duration = Duration;
    effect.nextPulse = Strikes[0];
    skillTimers[SpiritCatalog::SkeletonSkills][3] = Cooldown;
    levelOne.skillCooldown = (std::max)(levelOne.skillCooldown, Cooldown);
    spiritCastPose = Opening;
}

bool SkeletonRProtects(WorldPoint at) const
{
    using namespace SkeletonSkill::Realm;
    if (!controlling || !captured || capturedSpirit != SpiritCatalog::Skeleton)
    {
        return false;
    }
    return std::any_of(skillEffects.begin(),
                       skillEffects.end(),
                       [&](const SkillEffect& effect)
                       {
                           return IsSkeletonR(effect) && effect.caster == selectedCompanion &&
                                  effect.age >= Opening && effect.age < Opening + Active &&
                                  Distance(effect.origin, at) <= Radius;
                       });
}

void UpdateSkeletonR(SkillEffect& effect)
{
    using namespace SkeletonSkill::Realm;
    if (effect.age < Opening)
    {
        return;
    }
    if (!effect.applied)
    {
        effect.applied = true;
        domainShake = (std::max)(domainShake, .18f);
    }
    if (effect.stage >= 2 || effect.age < effect.nextPulse)
    {
        return;
    }
    const auto aim = SkeletonCageAim(effect);
    const int strike = effect.stage++;
    effect.nextPulse = strike == 0 ? Strikes[1] : Duration;
    const auto center = StrikeCenter(effect.origin, aim, strike);
    const auto blocked = [this](WorldPoint at)
    {
        return Blocked(at);
    };
    domainShake = (std::max)(domainShake, .16f);
    for (auto& enemy : levelOne.enemies)
    {
        if (enemy.health <= 0 || enemy.weakened || enemy.returning ||
            Distance(enemy.position, center) > HitRadius ||
            Distance(enemy.position, effect.origin) > Radius ||
            !LevelOne::ClearLine(effect.origin, enemy.position, blocked))
        {
            continue;
        }
        SkillHit(effect, enemy, Damage, true);
        if (enemy.health > 0 && !enemy.weakened && enemy.boss == 0)
        {
            enemy.stagger = (std::max)(enemy.stagger, .35f);
            enemy.phase = 0;
            enemy.phaseTime = 0;
        }
    }
}

void DrawSkeletonRealmFloor(WorldPoint origin, WorldPoint aim, float age)
{
    using namespace SkeletonSkill::Realm;
    using SkeletonSkill::Cage::At;
    using SkeletonSkill::Cage::Ease;
    const float appear = Ease((age - .44f) / (Opening - .44f));
    const float fade = appear * (1 - Ease((age - Opening - Active) / Fade));
    const double size = Radius * appear;
    const Point at = Screen(origin.x, origin.y, 1);
    r.Ellipse(at.x,
              at.y,
              static_cast<float>(size * 1.20),
              static_cast<float>(size * .608),
              Color(.017f, .054f, .060f, fade * .53f));
    for (int i = 0; i < 42; ++i)
    {
        const double a = i * 6.283185307 / 42;
        const double b = (i + .86) * 6.283185307 / 42;
        const auto from = At(origin, aim, size * std::cos(a), size * std::sin(a));
        const auto to = At(origin, aim, size * std::cos(b), size * std::sin(b));
        const float light = .46f + (i % 5) * .095f;
        r.Line(Screen(from.x, from.y, 2),
               Screen(to.x, to.y, 2),
               i % 5 == 0 ? 2.6f : 1.4f,
               Color(.13f, .72f, .69f, fade * light));
    }
    for (int i = 0; i < 13; ++i)
    {
        const double angle = i * 2.39996;
        const double reach = (12 + i % 4 * 8) * appear;
        auto previous = At(origin, aim, reach * std::cos(angle), reach * std::sin(angle));
        for (int j = 1; j <= 3; ++j)
        {
            const double length = reach + j * (4 + i % 4) * appear;
            const double a = angle + std::sin(i + j * 2) * .22;
            const auto next = At(origin, aim, length * std::cos(a), length * std::sin(a));
            r.Line(Screen(previous.x, previous.y, 2),
                   Screen(next.x, next.y, 2),
                   2.6f - j * .52f,
                   Color(.24f, 1.05f, .93f, fade * (.75f - .12f * j)));
            previous = next;
        }
    }
    for (int i = 0; i < 12; ++i)
    {
        const double angle = i * 2.39996 + age * .18;
        const auto p = At(origin, aim, size * std::cos(angle) * .81, size * std::sin(angle) * .81);
        r.EnergyParticle(Screen(p.x, p.y, 5 + i % 4 * 13),
                         19,
                         8,
                         -1.2f,
                         Color(.08f, .54f, .50f, fade * .15f),
                         age + i,
                         true);
    }
}

void DrawSkeletonArmorSnap(WorldPoint at, float age)
{
    const float t = (std::max)(0.f, (std::min)(1.f, age / .24f));
    const float pull = 1.f - SkeletonSkill::Cage::Ease(t);
    const float radius = 12 + 27 * pull;
    for (int i = 0; i < 10; ++i)
    {
        const float a = i * 2.39996f + t * 1.8f;
        const auto p =
            Screen(at.x + std::cos(a) * radius, at.y + std::sin(a) * radius, 24 + i % 5 * 12);
        r.EnergyParticle(
            p, 6 + pull * 5, 2, a + .45f, Color(.72f, 1.21f, 1.06f, pull * .64f), t + i, true);
    }
}

void DrawSkeletonRealmStrike(WorldPoint center, float elapsed)
{
    using namespace SkeletonSkill::Realm;
    const auto foot = Screen(center.x, center.y, 3);
    const float opacity = elapsed < 0 ? .38f + .52f * (1 + elapsed / Warning) : 1 - elapsed / .34f;
    for (int segment = 0; segment < 24; ++segment)
    {
        const double a = segment * 6.283185307 / 24;
        const double b = (segment + .83) * 6.283185307 / 24;
        r.Line(Screen(center.x + HitRadius * std::cos(a), center.y + HitRadius * std::sin(a), 3),
               Screen(center.x + HitRadius * std::cos(b), center.y + HitRadius * std::sin(b), 3),
               segment % 3 == 0 ? 3.f : 1.6f,
               Color(.31f, 1.10f, .94f, opacity));
    }
    if (elapsed < 0)
    {
        r.Ellipse(foot.x,
                  foot.y,
                  HitRadius * 1.20f,
                  HitRadius * .608f,
                  Color(.13f, .50f, .40f, opacity * .19f));
        return;
    }
    for (int i = 0; i < 16; ++i)
    {
        const double angle = i * 2.39996;
        const double radius = 8 + elapsed * (99 + i % 4 * 38);
        r.EnergyParticle(Screen(center.x + std::cos(angle) * radius,
                                center.y + std::sin(angle) * radius,
                                4 + elapsed * (24 + i % 5 * 38)),
                         9 - i % 4,
                         3,
                         static_cast<float>(angle),
                         i % 3 == 0 ? Color(1.1f, 1.0f, .79f, opacity)
                                    : Color(.19f, 1.04f, .91f, opacity * .68f),
                         elapsed + i,
                         true);
    }
}
