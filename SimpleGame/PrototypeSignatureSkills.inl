// Species-specific skills share the existing cast/effect lifecycle and scene graph.
WorldPoint SignatureSafePoint(WorldPoint origin, WorldPoint target)
{
    const int steps = (std::max)(1, int(std::ceil(Distance(origin, target) / 5.)));
    WorldPoint safe = origin;
    for (int i = 1; i <= steps; ++i)
    {
        const double t = double(i) / steps;
        const WorldPoint at = {origin.x + (target.x - origin.x) * t,
                               origin.y + (target.y - origin.y) * t};
        if (Blocked(at))
            break;
        safe = at;
    }
    return safe;
}

WorldPoint SignatureCenter(const SkillEffect& effect) const
{
    if (SignatureDash(effect) || (effect.species == SpiritCatalog::Pilgrim && effect.slot == 3))
        return effect.position;
    if (effect.slot == 0 || effect.slot == 2 ||
        (effect.species == SpiritCatalog::Eater && effect.slot == 1) ||
        (effect.slot == 3 && (effect.species == SpiritCatalog::Eater ||
                              effect.species == SpiritCatalog::Forgotten ||
                              effect.species == SpiritCatalog::Hands)))
        return effect.origin;
    return effect.target;
}

void StartSignatureSkill(SkillEffect& effect)
{
    const auto spec = SignatureSpec(effect.species, effect.slot);
    skillTimers[SpiritCatalog::Skills(effect.species)][effect.slot] = spec.cooldown;
    levelOne.skillCooldown = (std::max)(levelOne.skillCooldown, spec.cooldown);
    effect.position = effect.origin;
    effect.duration = spec.ready + spec.active + (effect.slot == 3 ? .65f : .32f);
    effect.nextPulse = spec.ready + (SignatureDash(effect) ? spec.active : 0.f);
    spiritCastPose = spec.ready + (SignatureDash(effect) ? spec.active : .42f);
    if (SignatureDash(effect))
    {
        StopMovement();
        effect.target = SignatureSafePoint(effect.origin, effect.target);
    }
    else if (effect.slot != 0 && spec.reach > 0)
        effect.target = SignatureSafePoint(effect.origin, effect.target);
    if (effect.species == SpiritCatalog::Skeleton && effect.slot == 1)
    {
        const double dx = effect.target.x - effect.origin.x, dy = effect.target.y - effect.origin.y;
        const double length = (std::max)(1., std::hypot(dx, dy));
        for (int i = -1; i <= 1; ++i)
        {
            const WorldPoint point = {effect.target.x - dy / length * i * 68.,
                                      effect.target.y + dx / length * i * 68.};
            effect.visualTrail.push_back(SignatureSafePoint(effect.origin, point));
        }
    }
    if (effect.species == SpiritCatalog::Eater)
    {
        static constexpr float budgets[] = {8, 10, 8, 18};
        effect.siphonBudget = budgets[effect.slot];
    }
}

void UpdateSignatureSkill(SkillEffect& effect, float dt)
{
    const auto spec = SignatureSpec(effect.species, effect.slot);
    if (effect.impactAge >= 0)
        effect.impactAge += dt;
    if (effect.age < spec.ready)
        return;
    const bool current = controlling && selectedCompanion == effect.caster &&
                         levelOne.ValidSpirit(effect.caster);
    const auto blocked = [this](WorldPoint p) { return Blocked(p); };
    const float elapsed = effect.age - spec.ready;
    if (SignatureDash(effect) && !effect.applied)
    {
        if (!current)
        {
            effect.age = effect.duration;
            return;
        }
        if (!effect.passiveTriggered)
        {
            effect.passiveTriggered = true;
            levelOne.spiritInvulnerability = (std::max)(levelOne.spiritInvulnerability, spec.active + .15f);
        }
        const double t = (std::min)(1., double(elapsed / spec.active));
        const WorldPoint destination = {effect.origin.x + (effect.target.x - effect.origin.x) * t,
                                        effect.origin.y + (effect.target.y - effect.origin.y) * t};
        LevelOne::Move(spirit, {destination.x - spirit.x, destination.y - spirit.y}, blocked);
        effect.position = spirit;
        if (effect.visualTrail.empty() || Distance(effect.visualTrail.back(), spirit) > 8.)
        {
            if (effect.visualTrail.size() >= 12)
                effect.visualTrail.erase(effect.visualTrail.begin());
            effect.visualTrail.push_back(spirit);
        }
    }
    if (effect.species == SpiritCatalog::Pilgrim && effect.slot == 3)
    {
        const double t = (std::min)(1., double(elapsed / spec.active));
        effect.position = {effect.origin.x + (effect.target.x - effect.origin.x) * t,
                           effect.origin.y + (effect.target.y - effect.origin.y) * t};
    }
    if (effect.stage >= spec.pulses || effect.age < effect.nextPulse)
        return;
    const int pulse = effect.stage++;
    effect.nextPulse = spec.ready + spec.active * effect.stage / spec.pulses;
    effect.applied = true;
    effect.impacts.clear();
    effect.impactAge = 0;
    if (effect.slot == 3 && pulse == 0)
    {
        domainShake = (std::max)(domainShake, .24f);
        if (current && effect.species == SpiritCatalog::Hands)
            levelOne.spiritInvulnerability = (std::max)(levelOne.spiritInvulnerability, 1.5f);
    }
    if (effect.slot == 2 && !SignatureDash(effect))
    {
        if (!current)
            return;
        if (effect.species == SpiritCatalog::Forgotten)
        {
            spiritHasteTime = 1.8f;
            levelOne.spiritInvulnerability = (std::max)(levelOne.spiritInvulnerability, .65f);
        }
        else if (effect.species == SpiritCatalog::Hands)
        {
            levelOne.health = (std::min)(levelOne.MaximumHealth(), levelOne.health + 12.f);
            auto& member = levelOne.collection[effect.caster];
            member.guardCharge = (std::min)(3, member.guardCharge + 1);
            levelOne.spiritInvulnerability = (std::max)(levelOne.spiritInvulnerability, 1.25f);
        }
        else if (effect.species == SpiritCatalog::Saint)
        {
            auto& member = levelOne.collection[effect.caster];
            levelOne.health = (std::min)(levelOne.MaximumHealth(), levelOne.health + 12.f);
            member.health = (std::min)(100.f, member.health + 20.f);
            levelOne.spiritInvulnerability = (std::max)(levelOne.spiritInvulnerability, .45f);
        }
        return;
    }
    WorldPoint center = SignatureCenter(effect);
    if (effect.species == SpiritCatalog::Skeleton && effect.slot == 1 &&
        pulse < int(effect.visualTrail.size()))
        center = effect.visualTrail[pulse];
    if (effect.species == SpiritCatalog::Forgotten && effect.slot == 1 &&
        Distance(StoryLayout::SaintSeal, center) < spec.radius)
        if (auto* saint = SaintAtSeal())
            BreakSaintSeal(*saint, effect.origin);

    const double dx = effect.target.x - effect.origin.x, dy = effect.target.y - effect.origin.y;
    const double aimLength = (std::max)(1., std::hypot(dx, dy));
    for (auto& enemy : levelOne.enemies)
    {
        if (enemy.health <= 0 || enemy.weakened || enemy.returning)
            continue;
        WorldPoint source = center;
        bool hit = Distance(enemy.position, center) <= spec.radius;
        if (effect.species == SpiritCatalog::Eater && effect.slot == 0)
        {
            const double ex = enemy.position.x - effect.origin.x, ey = enemy.position.y - effect.origin.y;
            const double d = std::hypot(ex, ey);
            hit = d <= spec.radius && ex * dx + ey * dy >= .45 * d * aimLength;
            source = effect.origin;
        }
        else if (SignatureDash(effect) && effect.species != SpiritCatalog::Skeleton)
        {
            const double vx = effect.position.x - effect.origin.x, vy = effect.position.y - effect.origin.y;
            const double t = (std::max)(0., (std::min)(1.,
                ((enemy.position.x - effect.origin.x) * vx + (enemy.position.y - effect.origin.y) * vy) /
                (vx * vx + vy * vy + .0001)));
            source = {effect.origin.x + vx * t, effect.origin.y + vy * t};
            hit = Distance(enemy.position, source) <= spec.radius;
        }
        if (!hit || !LevelOne::ClearLine(source, enemy.position, blocked))
            continue;
        float factor = spec.damage;
        if (effect.species == SpiritCatalog::Skeleton && effect.slot == 2 &&
            LevelOne::RearAttack(enemy, effect.position))
            factor *= 1.5f;
        if (effect.species == SpiritCatalog::Saint && effect.slot == 3 && pulse == spec.pulses - 1)
            factor *= 1.5f;
        if (effect.species == SpiritCatalog::Skeleton && effect.slot == 1)
        {
            if (std::any_of(effect.struck.begin(), effect.struck.end(), [&](WorldPoint home)
                            {
                                return Distance(home, enemy.home) < .01;
                            }))
                continue;
            effect.struck.push_back(enemy.home);
        }
        SkillHit(effect, enemy, factor, effect.slot == 0 || effect.slot == 2,
                 effect.slot != 3 || pulse == 0);
        if (effect.impacts.size() < 8)
            effect.impacts.push_back(enemy.position);
        if (enemy.health <= 0 || enemy.weakened || enemy.boss == 12 ||
            (enemy.boss == StoryEncounter::BellWraith && levelOne.shrineFrames != 3))
            continue;
        float slow = 0, stagger = 0;
        switch (effect.species)
        {
        case SpiritCatalog::Forgotten:
            if (effect.slot == 1) stagger = slow = 1.4f;
            else if (pulse == 1 || pulse == 4) stagger = slow = .55f;
            break;
        case SpiritCatalog::Pilgrim:
            slow = effect.slot == 1 ? 1.1f : .55f;
            break;
        case SpiritCatalog::Hands:
            stagger = slow = effect.slot == 1 ? 1.25f : .3f;
            break;
        case SpiritCatalog::Saint:
            slow = .85f;
            break;
        case SpiritCatalog::Eater:
            slow = effect.slot == 1 ? 1.4f : .65f;
            stagger = effect.slot == 1 ? .7f : effect.slot == 0 ? .35f : .18f;
            if (enemy.boss == 0 && (effect.slot == 0 || effect.slot == 3))
            {
                const double d = Distance(enemy.position, center);
                if (d > 36.)
                    LevelOne::Move(enemy.position,
                        {(center.x - enemy.position.x) / d * 22.,
                         (center.y - enemy.position.y) / d * 22.}, blocked, &enemy.trail);
            }
            break;
        case SpiritCatalog::Skeleton:
            stagger = .2f;
            slow = effect.slot == 1 ? 1.15f : .55f;
            break;
        }
        enemy.slowed = (std::max)(enemy.slowed, slow);
        if (enemy.boss == 0 && stagger > 0)
        {
            enemy.stagger = (std::max)(enemy.stagger, stagger);
            enemy.phase = 0;
            enemy.phaseTime = 0;
        }
    }
    if (effect.species == SpiritCatalog::Hands && effect.slot == 1 && !effect.impacts.empty() &&
        levelOne.ValidSpirit(effect.caster))
    {
        auto& member = levelOne.collection[effect.caster];
        member.guardCharge = (std::min)(3, member.guardCharge + 1);
    }
}

Color SignatureTint(int species) const
{
    switch (species)
    {
    case SpiritCatalog::Forgotten: return Color(.38f, .86f, 1.5f);
    case SpiritCatalog::Pilgrim: return Color(1.9f, .60f, .18f);
    case SpiritCatalog::Hands: return Color(1.4f, 1.15f, .48f);
    case SpiritCatalog::Saint: return Color(.86f, .46f, 1.8f);
    case SpiritCatalog::Eater: return Color(.94f, .15f, .67f);
    default: return Color(.9f, 1.22f, 1.36f);
    }
}

static std::string SignatureBoneKey(int shard, int tier)
{
    return "signature-bone-v1:" + std::to_string(shard) + ":" + std::to_string(tier);
}

void WarmSignatureBones()
{
    const Point origin = Screen(camera.x, camera.y, 0);
    for (int shard = 0; shard < 3; ++shard)
        for (int tier = 1; tier <= 4; ++tier)
            if (r.BeginCachedMesh(SignatureBoneKey(shard, tier), origin))
            {
                DrawSkeletonShard(camera, {0, -1}, shard, 0, 1.f, tier * .25f);
                r.EndCachedMesh();
            }
}

void DrawSignatureBone(WorldPoint at, int shard, float elevation, float scale, float alpha)
{
    if (alpha <= .01f || scale <= .01f || !CharacterInView(at, 100))
        return;
    // Cache a fixed orientation and four opacity tiers. Only translation/scale changes per frame.
    const int tier = (std::max)(1, (std::min)(4, int(std::ceil(alpha * 4.f))));
    const std::string key = SignatureBoneKey(shard, tier);
    const Point origin = Screen(at.x, at.y, elevation);
    if (r.BeginCachedMesh(key, origin))
    {
        DrawSkeletonShard(at, {0, -1}, shard, elevation, 1.f, tier * .25f);
        r.EndCachedMesh();
    }
    r.DrawCachedMesh(key, origin, scale);
}

void DrawSignatureSkill(const SkillEffect& effect)
{
    const auto spec = SignatureSpec(effect.species, effect.slot);
    const float elapsed = effect.age - spec.ready;
    if (effect.slot == 3 && elapsed < 0)
        return;
    const float fade = (std::max)(0.f, (std::min)(1.f, (effect.duration - effect.age) / .32f));
    const auto tint = SignatureTint(effect.species);
    const auto center = SignatureCenter(effect);
    const bool newSpecies = effect.species == SpiritCatalog::Eater || effect.species == SpiritCatalog::Skeleton;
    if (!newSpecies)
    {
        if (effect.slot == 3)
        {
            SkillEffect authored = effect;
            authored.age = elapsed;
            authored.duration -= spec.ready;
            DrawSpiritSkill(authored);
        }
        else
            DrawSpiritSkill(effect);
    }
    if (SignatureDash(effect))
    {
        for (size_t i = 0; i < effect.visualTrail.size(); ++i)
        {
            const auto at = effect.visualTrail[i];
            const float alpha = fade * float(i + 1) / (std::max)(size_t(1), effect.visualTrail.size());
            r.EnergyParticle(Screen(at.x, at.y, 24), 24, 11, float(i) * .5f,
                Color(tint.r, tint.g, tint.b, alpha * .55f), effect.age + i, true);
        }
        if (elapsed < 0)
            r.EnergyParticle(Screen(effect.origin.x, effect.origin.y, 26), 30, 18, 0,
                Color(tint.r, tint.g, tint.b, fade * .7f), effect.age, true);
    }
    else if (effect.species == SpiritCatalog::Skeleton && effect.slot == 1)
    {
        for (size_t i = 0; i < effect.visualTrail.size(); ++i)
        {
            const float time = elapsed - spec.active * float(i) / spec.pulses;
            const float growth = (std::max)(.04f, (std::min)(1.f, time / .22f));
            const auto at = effect.visualTrail[i];
            const float alpha = fade * (time < 0 ? .28f : 1.f);
            for (int bone = 0; bone < 3; ++bone)
                DrawSignatureBone({at.x + (bone - 1) * 15., at.y + (bone % 2) * 9.},
                    bone, 12 + growth * 40, growth * 1.35f, alpha);
        }
    }
    else if (spec.radius > 0)
    {
        const float pulse = effect.impactAge < 0 ? 0.f : (std::min)(1.f, effect.impactAge / .42f);
        const float ringRadius = elapsed < 0 ? spec.radius :
            effect.species == SpiritCatalog::Eater && effect.slot == 0
                ? spec.radius * (1.f - .62f * pulse) : spec.radius * (.94f + .12f * pulse);
        const double aim = std::atan2(effect.target.y - effect.origin.y, effect.target.x - effect.origin.x);
        const bool cone = effect.species == SpiritCatalog::Eater && effect.slot == 0;
        const int count = cone ? 18 : 26;
        for (int i = 0; i < count; ++i)
        {
            const double a = cone ? aim - 1.104 + 2.208 * i / (count - 1.) : i * 6.2831853 / count;
            const double drift = cone ? std::sin(i * 2.2 + effect.age * 8) * 9 : 0;
            const WorldPoint at = {center.x + std::cos(a) * ringRadius,
                                   center.y + std::sin(a) * ringRadius};
            const float opacity = fade * (elapsed < 0 ? .22f : (1.f - pulse) * .72f);
            r.EnergyParticle(Screen(at.x, at.y, 12 + drift), 15 + (i % 3) * 5, 8,
                float(a + 1.57), Color(tint.r, tint.g, tint.b, opacity), effect.age + i, true);
            if (cone && i % 2 == 0)
            {
                // Two inward-curving rows of soul wisps close like a maw instead of a round blast.
                const float lift = 20.f + 14.f * std::sin(float(i) * .8f);
                const Point upper = Screen(at.x, at.y, lift + 16), lower = Screen(at.x, at.y, lift * .3f);
                r.EnergyParticle(upper, 24, 7, float(a + 2.4),
                    Color(.83f, .35f, 1.1f, opacity * .75f), effect.age + i, true);
                r.EnergyParticle(lower, 18, 6, float(a - 2.4),
                    Color(.36f, .08f, .49f, opacity * .85f), effect.age + i, true);
            }
            if (newSpecies && effect.slot == 3 && i % 3 == 0)
            {
                if (effect.species == SpiritCatalog::Skeleton)
                    DrawSignatureBone(at, (i / 3) % 3, 12 + (1.f - pulse) * 26,
                                      .9f, fade * .9f);
                else
                    r.EnergyParticle(Screen(at.x, at.y, 38 + 14 * std::sin(effect.age * 5 + i)),
                        31, 18, float(a), Color(.22f, .025f, .30f, opacity * .9f), effect.age + i, true);
            }
        }
    }
    if (effect.impactAge >= 0 && effect.impactAge < .35f)
    {
        const float alpha = 1.f - effect.impactAge / .35f;
        for (const auto& at : effect.impacts)
            r.EnergyParticle(Screen(at.x, at.y, 32), 27 + 22 * effect.impactAge, 12, 1.3f,
                Color(tint.r, tint.g, tint.b, alpha * fade), effect.age, true);
    }
}
