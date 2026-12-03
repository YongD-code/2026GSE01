void DrawSkeletonSlideEcho(WorldPoint origin, WorldPoint aim, float age)
{
    using namespace SkeletonSkill;
    const float elapsed = age - Slide::Ready;
    const float appear = Cage::Ease(elapsed / .065f);
    const float fade = 1.f - Cage::Ease((elapsed - .13f) / .56f);
    const float alpha = appear * fade;
    if (alpha <= .01f)
    {
        return;
    }

    static constexpr auto centers = []
    {
        constexpr int rings = 9, ringSize = 7;
        static_assert(rings * ringSize == SkeletonRibMesh::VertexCount);
        std::array<std::array<SkeletonRibMesh::Vertex, rings>, 3> result = {};
        for (int pair = 0; pair < 3; ++pair)
        {
            for (int ring = 0; ring < rings; ++ring)
            {
                auto& center = result[pair][ring];
                for (int i = 0; i < ringSize; ++i)
                {
                    const auto at = SkeletonRibMesh::Vertices[pair][ring * ringSize + i];
                    center.x += at.x / ringSize;
                    center.y += at.y / ringSize;
                    center.z += at.z / ringSize;
                }
            }
        }
        return result;
    }();

    // Each pair hangs at a different height, then drops and peels outward.
    for (int pair = 0; pair < 3; ++pair)
    {
        const float drop = Cage::Ease((elapsed - .15f - pair * .065f) / .47f);
        for (int side : {-1, 1})
        {
            ::Point previous = {};
            for (int ring = 0; ring < 9; ++ring)
            {
                const auto center = centers[pair][ring];
                const float back = -10 - drop * (5 + pair * 4);
                const float along = back + center.z * (.32f + pair * .02f) + center.x * .28f;
                const float across =
                    side * ((SkeletonRibMesh::Bases[pair].width + center.y) * (.29f + drop * .16f) +
                            6.f * drop);
                const float height =
                    (std::max)(1.f, (58 - pair * 9 - center.z * .13f) * (1 - drop * drop));
                const auto at = Cage::At(origin, aim, along, across);
                const ::Point next = Screen(at.x, at.y, height);
                if (ring > 0)
                {
                    const float width = 2.9f - ring * .26f;
                    r.Line(previous, next, width * 2.75f, Color(.045f, .40f, .42f, alpha * .23f));
                    r.Line(previous, next, width, Color(.53f, 1.15f, 1.02f, alpha * .78f));
                }
                previous = next;
            }
        }
    }
    for (int chip = 0; chip < 7; ++chip)
    {
        const float sink = elapsed * (17 + chip * 4);
        const auto at =
            Cage::At(origin, aim, -9 - elapsed * (14 + chip * 2), (chip - 3) * (2 + elapsed * 5));
        r.EnergyParticle(Screen(at.x, at.y, (std::max)(0.f, 40.f + chip % 3 * 8.f - sink)),
                         3.5f,
                         1.8f,
                         chip * .4f,
                         Color(.26f, .81f, .76f, alpha * .44f),
                         age + chip,
                         true);
    }
}

void DrawSkeletonSlideTrail(WorldPoint origin,
                            WorldPoint aim,
                            WorldPoint end,
                            const std::vector<WorldPoint>& trail,
                            float age)
{
    const float opacity =
        1.f - SkeletonSkill::Cage::Ease(
                  (age - SkeletonSkill::Slide::Ready - SkeletonSkill::Slide::Travel) / .27f);
    const double length = Distance(origin, end);
    if (length < 4 || opacity <= .01f)
    {
        return;
    }
    const float angle =
        static_cast<float>(std::atan2((aim.x + aim.y) * .43, (aim.x - aim.y) * .85));
    for (size_t i = 0; i < trail.size(); ++i)
    {
        const auto at = trail[i];
        const float tail = 1.f - static_cast<float>(Distance(at, end) / length);
        const float alpha = opacity * (.19f + .29f * tail);
        r.EnergyParticle(Screen(at.x, at.y, 9 + i % 3 * 2),
                         13,
                         3,
                         angle,
                         Color(.19f, .65f, .64f, alpha),
                         age + i,
                         true);
    }
}
