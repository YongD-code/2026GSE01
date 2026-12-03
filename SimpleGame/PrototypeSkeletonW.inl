WorldPoint SkeletonCageAim(const SkillEffect& effect) const
{
    const double length = Distance(effect.origin, effect.target);
    if (length < .01)
    {
        return {1., 0.};
    }
    return {(effect.target.x - effect.origin.x) / length,
            (effect.target.y - effect.origin.y) / length};
}

WorldPoint SkeletonRibBase(WorldPoint center, WorldPoint aim, int rib) const
{
    const auto base = SkeletonRibMesh::Bases[rib / 2];
    const int side = rib % 2 == 0 ? 1 : -1;
    return SkeletonSkill::Cage::At(center, aim, base.x + side * 2.4, base.width * side);
}

void DrawSkeletonCageFloor(WorldPoint center, WorldPoint aim, float age)
{
    using namespace SkeletonSkill::Cage;
    constexpr int segments = 32;
    const float release = Ease((age - Close - Hold) / Fade);
    const float warning = Ease(age / .14f) * (1 - release);
    const float surge = 1 - Ease((age - Close) / .2f);
    for (int i = 0; i < segments; ++i)
    {
        const double a = i * 6.283185307 / segments;
        const double b = (i + 1) * 6.283185307 / segments;
        const auto from = At(center, aim, Radius * std::cos(a), Radius * std::sin(a));
        const auto to = At(center, aim, Radius * std::cos(b), Radius * std::sin(b));
        const float light = i % 4 == 0 ? .6f : .28f;
        r.Line(Screen(from.x, from.y, 1),
               Screen(to.x, to.y, 1),
               1.1f + 1.15f * surge,
               Color(.16f, .79f, .76f, light * warning));
    }
    for (int rib = 0; rib < RibCount; ++rib)
    {
        const auto base = SkeletonRibBase(center, aim, rib);
        const int side = rib % 2 == 0 ? 1 : -1;
        const auto edge = At(base, aim, 3.0, side * 7.0);
        const auto fault = At(base, aim, -4.0, side * 13.0);
        const float glow = warning * (.17f + .52f * surge);
        r.Line(Screen(base.x, base.y, 1),
               Screen(edge.x, edge.y, 1),
               2.f,
               Color(.12f, .91f, .83f, glow));
        r.Line(Screen(edge.x, edge.y, 1),
               Screen(fault.x, fault.y, 1),
               1.f,
               Color(.1f, .67f, .64f, glow));
    }
}

void DrawSkeletonCageRib(WorldPoint base, WorldPoint aim, int rib, float age)
{
    using namespace SkeletonSkill::Cage;
    const int pair = rib / 2;
    const int side = rib % 2 == 0 ? 1 : -1;
    const float rise = Ease((age - .06f - .038f * std::abs(pair - 1.5f)) / .32f);
    if (rise <= .01f)
    {
        return;
    }
    const float closing = Ease((age - .32f) / (Close - .32f));
    const float release = Ease((age - Close - Hold) / Fade);
    const float tilt = -.52f * (1 - closing) + .19f * release;
    const float scale = rise * (1 - .72f * release);
    const float alpha = Ease(rise * 1.6f) * (1 - release);
    const float c = std::cos(tilt), s = std::sin(tilt);

    struct Projected
    {
        ::Point screen;
        float depth;
    };

    std::array<Projected, SkeletonRibMesh::VertexCount> projected;
    const auto& vertices = SkeletonRibMesh::Vertices[pair];
    for (size_t i = 0; i < vertices.size(); ++i)
    {
        const auto& vertex = vertices[i];
        const float y = (vertex.y * c - vertex.z * s) * scale;
        const float z = (vertex.y * s + vertex.z * c) * scale - 24 * release;
        const auto at = At(base, aim, vertex.x * scale, y * side);
        const float height = (std::max)(0.f, z);
        const float depth = static_cast<float>((at.x - base.x) + (at.y - base.y)) + height * 1.5f;
        projected[i] = {Screen(at.x, at.y, height), depth};
    }

    struct VisibleFace
    {
        int face;
        float depth, light;
    };

    std::array<VisibleFace, SkeletonRibMesh::Faces.size()> visible;
    size_t count = 0;
    for (int i = 0; i < static_cast<int>(SkeletonRibMesh::Faces.size()); ++i)
    {
        const auto& face = SkeletonRibMesh::Faces[i];
        const auto& a = projected[face.a];
        const auto& b = projected[face.b];
        const auto& c = projected[face.c];
        const float area = (b.screen.x - a.screen.x) * (c.screen.y - a.screen.y) -
                           (b.screen.y - a.screen.y) * (c.screen.x - a.screen.x);
        if (area * side <= .04f)
        {
            continue;
        }
        const float light =
            .67f +
            .33f * Ease((vertices[face.a].z + vertices[face.b].z + vertices[face.c].z) / 140.f);
        visible[count++] = {i, a.depth + b.depth + c.depth, light};
    }
    std::sort(visible.begin(),
              visible.begin() + count,
              [](const VisibleFace& a, const VisibleFace& b)
              {
                  return a.depth < b.depth;
              });
    for (size_t i = 0; i < count; ++i)
    {
        const auto& face = SkeletonRibMesh::Faces[visible[i].face];
        const auto color = SkeletonRibMesh::Palette[face.material];
        const float light = visible[i].light;
        r.Triangle(projected[face.a].screen,
                   projected[face.b].screen,
                   projected[face.c].screen,
                   Color(color.x * light, color.y * light, color.z * light, alpha));
    }
}

void DrawSkeletonCageImpact(WorldPoint center, WorldPoint aim, float impactAge)
{
    const float fade = 1.f - SkeletonSkill::Cage::Ease(impactAge / SkeletonSkill::Cage::Fade);
    for (int i = 0; i < 10; ++i)
    {
        const double angle = i * 2.3999632;
        const double radius = 4 + impactAge * (45 + i % 3 * 18);
        const auto at = SkeletonSkill::Cage::At(
            center, aim, std::cos(angle) * radius, std::sin(angle) * radius);
        r.EnergyParticle(Screen(at.x, at.y, 28 + i % 4 * 8 - impactAge * 20),
                         5,
                         2,
                         static_cast<float>(angle),
                         Color(.18f, .93f, .80f, .72f * fade),
                         impactAge + i,
                         true);
    }
}
