// Authored story props use the existing story actors and cached static meshes.
void Prototype::DrawSaintSeal(WorldPoint at, bool broken, bool charging)
{
    const Point ground = Screen(at.x, at.y);
    static const std::string intactKey = "saint-seal:intact";
    static const std::string brokenKey = "saint-seal:broken";
    const auto& key = broken ? brokenKey : intactKey;
    if (r.BeginCachedMesh(key, ground))
    {
        Box(at.x - 18,
            at.y - 14,
            36,
            28,
            5,
            Color(.25f, .26f, .26f),
            Color(.15f, .16f, .18f),
            Color(.1f, .11f, .13f));
        const Point left = Screen(at.x - 11, at.y - 8, 6);
        const Point right = Screen(at.x + 11, at.y + 8, 6);
        if (broken)
        {
            const Point split = Screen(at.x + 2, at.y - 4, 6);
            r.Line(left, split, 2, Color(.07f, .06f, .08f));
            r.Line(split, right, 2, Color(.07f, .06f, .08f));
        }
        else
        {
            r.Line(left, right, 3, Color(.48f, .29f, .17f));
            r.Line(Screen(at.x - 8, at.y + 8, 6),
                   Screen(at.x + 8, at.y - 8, 6),
                   2,
                   Color(.55f, .35f, .2f));
        }
        r.EndCachedMesh();
    }
    r.DrawCachedMesh(key, ground);
    if (charging)
    {
        const Point core = Screen(at.x, at.y, 9);
        const float pulse = .65f + .35f * std::sin(time * 16);
        r.Ellipse(core.x, core.y, 23, 10, Color(1.f, .63f, .22f, .28f + pulse * .24f));
        r.Line(Screen(at.x - 10, at.y - 7, 7),
               Screen(at.x + 10, at.y + 7, 7),
               3,
               Color(1.f, .9f, .56f));
        for (int i = 0; i < 6; ++i)
        {
            const float rise = std::fmod(time * 1.6f + i / 6.f, 1.f);
            const Point spark = Screen(at.x + (i - 2.5) * 4, at.y, 9 + rise * 24);
            r.Ellipse(spark.x, spark.y, 2, 2, Color(1.f, .76f, .38f, 1.f - rise));
        }
    }
}

void Prototype::StoryFacade(const Object& building)
{
    const auto& o = building;
    const Point origin = Screen(o.x, o.y);
    if (origin.x < -600 || origin.x > width + 600 || origin.y < -350 || origin.y > height + 500)
    {
        return;
    }
    const std::string key = "story-facade-v1:" + std::to_string(int(o.x));
    if (r.BeginCachedMesh(key, origin))
    {
        const double front = o.y + o.d - 11;
        const Color dark(.12f, .14f, .15f), wood(.37f, .24f, .13f), paper(.81f, .74f, .55f);
        auto p = [&](double x, double z)
        {
            return Screen(o.x + x, front, z);
        };
        if (o.x == 1900)
        {
            // Detention hall: barred windows and riveted reinforced entrance.
            for (int side = 0; side < 2; ++side)
            {
                const double start = side ? o.w * .70 : o.w * .08;
                for (int bar = 0; bar < 5; ++bar)
                {
                    r.Line(p(start + bar * 6, 25), p(start + bar * 6, 65), 3, dark);
                }
                r.Line(p(start - 2, 35), p(start + 26, 35), 3, dark);
            }
            for (int z = 20; z < 70; z += 18)
            {
                r.Line(p(o.w * .38, z), p(o.w * .62, z), 4, wood);
            }
        }
        else if (o.x == 2440 || o.x == 2740 || o.x == 2200 || o.x == 2360)
        {
            // Shipping depots: crossed braces, loading doors and cargo seals.
            r.Line(p(o.w * .36, 12), p(o.w * .64, o.h * .53), 5, wood);
            r.Line(p(o.w * .64, 12), p(o.w * .36, o.h * .53), 5, wood);
            for (int i = 0; i < 3; ++i)
            {
                const double x = o.w * .12 + i * 12;
                r.Quad(p(x, 50), p(x + 7, 50), p(x + 7, 66), p(x, 66), paper);
                r.Line(p(x + 2, 53), p(x + 5, 63), 1, dark);
            }
        }
        else if (o.x == 3060 || o.x == 1570 || o.x == 940 || o.x == 1380)
        {
            // Sacred hall: braided entrance rope and folded paper wards.
            for (int i = 0; i < 12; ++i)
            {
                const double x = o.w * .2 + o.w * .6 * i / 12;
                const double next = o.w * .2 + o.w * .6 * (i + 1) / 12;
                r.Line(p(x, o.h * .65 - std::sin(i * 3.14159 / 12) * 8),
                       p(next, o.h * .65 - std::sin((i + 1) * 3.14159 / 12) * 8),
                       4,
                       wood);
            }
            for (int i = 0; i < 5; ++i)
            {
                const double x = o.w * .27 + i * o.w * .11, z = o.h * .65 - 8;
                r.Line(p(x, z), p(x - 4, z - 8), 4, paper);
                r.Line(p(x - 4, z - 8), p(x + 3, z - 11), 4, paper);
                r.Line(p(x + 3, z - 11), p(x - 2, z - 18), 4, paper);
            }
        }
        else
        {
            // Roadside shop: fabric doorway curtains and timber signboard.
            for (int i = 0; i < 4; ++i)
            {
                const double x = o.w * .34 + i * o.w * .08;
                r.Quad(p(x, o.h * .59),
                       p(x + o.w * .07, o.h * .59),
                       p(x + o.w * .07, o.h * .42),
                       p(x, o.h * .42),
                       Color(.25f, .33f, .32f));
            }
            r.Line(p(o.w * .15, o.h * .55), p(o.w * .15, o.h * .85), 8, wood);
            r.Line(p(o.w * .15, o.h * .59), p(o.w * .15, o.h * .79), 2, paper);
        }
        r.EndCachedMesh();
    }
    r.DrawCachedMesh(key, origin);
}

void Prototype::StoryProp(const StoryLayout::Site& site, WorldPoint at)
{
    const Point origin = Screen(at.x, at.y);
    const char* cachePrefix =
        site.id == "cell" || site.id == "ledger" ? "story-detail-v7:" : "story-detail-v6:";
    const bool fragmentCollected =
        site.id == "order_seal_fragment" && chapter.step > chapter.Index("C202_SEAL");
    const bool collected =
        fragmentCollected || (site.id == "seal" && chapter.step > chapter.Index("P007_SEAL")) ||
        (site.id == "shrine_gate" && chapter.step > chapter.Index("C203_APPROACH")) ||
        (site.id == "shrine_frame_a" && (levelOne.shrineFrames & 1)) ||
        (site.id == "shrine_frame_b" && (levelOne.shrineFrames & 2)) ||
        (site.id == "shrine_ledger" && chapter.step > chapter.Index("C203_LEDGER")) ||
        ((site.id == "gar_index" || site.id == "gar_external") && (levelOne.garRecords & 1)) ||
        (site.id == "gar_ledger" && (levelOne.garRecords & 2)) ||
        (site.id == "gar_copy" && (levelOne.garRecords & 4)) ||
        (site.id == "city_anchor_a" && (levelOne.city.anchors & 1)) ||
        (site.id == "city_anchor_b" && (levelOne.city.anchors & 2)) ||
        (site.id == "city_anchor_c" && (levelOne.city.anchors & 4)) ||
        (site.id == "city_facility" && chapter.step > chapter.Index("C307")) ||
        (site.id == "lab_access" && (levelOne.lab.access & 1)) ||
        (site.id == "lab_pipe_a" && levelOne.lab.rescue >= 1) ||
        (site.id == "lab_pipe_b" && levelOne.lab.rescue >= 2) ||
        (site.id == "lab_separator" && levelOne.lab.rescue >= 3) ||
        (site.id == "lab_power_a" && (levelOne.lab.powerSeals & 1)) ||
        (site.id == "lab_power_b" && (levelOne.lab.powerSeals & 2)) ||
        (site.id == "lab_evacuation" && levelOne.lab.evacuated) ||
        (site.id == "op_pipe_a" && levelOne.operation.separated >= 1) ||
        (site.id == "op_pipe_b" && levelOne.operation.separated >= 2) ||
        (site.id == "op_separate" && levelOne.operation.separated >= 3) ||
        (site.id == "op_support_relay" && (levelOne.operation.support & 2)) ||
        (site.id == "op_final_gate" && levelOne.operation.opened) ||
        (site.id == "final_anchor_a" && (levelOne.finale.anchors & 1)) ||
        (site.id == "final_anchor_b" && (levelOne.finale.anchors & 2)) ||
        (site.id == "final_anchor_c" && (levelOne.finale.anchors & 4)) ||
        (site.id == "final_name_a" && (levelOne.finale.nameLinks & 1)) ||
        (site.id == "final_name_b" && (levelOne.finale.nameLinks & 2)) ||
        (site.id == "final_name_c" && (levelOne.finale.nameLinks & 4)) ||
        (site.id == "final_pipe_a" && levelOne.finale.pipes >= 1) ||
        (site.id == "final_pipe_b" && levelOne.finale.pipes >= 2) ||
        (site.id == "final_separator" && levelOne.finale.pipes >= 3) ||
        (site.id == "final_seal_a" && (levelOne.finale.seals & 1)) ||
        (site.id == "final_seal_b" && (levelOne.finale.seals & 2)) ||
        (site.id == "final_seal_c" && (levelOne.finale.seals & 4));
    const std::string key = cachePrefix + site.id +
                            (StoryCharacterModel(site.id) ? ":workstation" : "") +
                            (collected ? ":collected" : ":present");
    if (r.BeginCachedMesh(key, origin))
    {
        const Color wood(.27f, .18f, .11f), edge(.12f, .10f, .085f), timber(.46f, .32f, .19f);
        const Color stone(.40f, .43f, .43f), ink(.12f, .15f, .17f), paper(.81f, .75f, .57f);
        const Color red(.56f, .15f, .10f), metal(.32f, .35f, .39f);
        auto p = [&](double x, double y, double z = 0.)
        {
            return Screen(at.x + x, at.y + y, z);
        };
        auto line =
            [&](double x, double y, double z, double u, double v, double h, float w, Color c)
        {
            r.Line(p(x, y, z), p(u, v, h), w, c);
        };
        auto box = [&](double x, double y, double w, double d, double h, Color c)
        {
            Box(at.x + x,
                at.y + y,
                w,
                d,
                h,
                c,
                Color(c.r * .8f, c.g * .8f, c.b * .8f),
                Color(c.r * .6f, c.g * .6f, c.b * .6f));
        };
        auto sheet = [&](double x, double y, double z, double w, double d)
        {
            r.Quad(p(x, y, z), p(x + w, y, z), p(x + w, y + d, z), p(x, y + d, z), paper);
            for (int i = 0; i < 4; ++i)
            {
                line(x + 2, y + 2 + i * 2, z + .3, x + w - 2, y + 2 + i * 2, z + .3, 1, ink);
            }
        };
        auto lantern = [&](double x, double y)
        {
            box(x - 7, y - 7, 14, 14, 5, stone);
            line(x, y, 5, x, y, 30, 5, stone);
            const Point light = p(x, y, 37);
            r.Ellipse(light.x, light.y, 6, 8, Color(.86f, .52f, .19f));
            r.Triangle(p(x - 11, y, 43), p(x, y, 52), p(x + 11, y, 43), ink);
        };
        auto desk = [&]()
        {
            box(-23, -35, 46, 23, 26, wood);
            for (int i = 0; i < 5; ++i)
            {
                line(-22 + i * 9, -35, 27, -22 + i * 9, -12, 27, 1, edge);
            }
        };
        if (site.id == "cart")
        {
            box(-28, -18, 56, 34, 12, wood);
            for (int i = 0; i < 6; ++i)
            {
                line(-27 + i * 10, -18, 14, -27 + i * 10, 16, 14, 2, timber);
            }
            for (int side = -1; side <= 1; side += 2)
            {
                for (int rail = 0; rail < 3; ++rail)
                {
                    line(-28, side * 18, 18 + rail * 6, 22, side * 18, 18 + rail * 6, 3, timber);
                }
                const Point wheel = p(0, side * 23, 10);
                r.Ellipse(wheel.x, wheel.y, 15, 16, edge);
                r.Ellipse(wheel.x, wheel.y, 11, 12, timber);
                for (int spoke = 0; spoke < 6; ++spoke)
                {
                    const float a = spoke * 1.0472f;
                    r.Line(
                        wheel, {wheel.x + std::cos(a) * 11, wheel.y + std::sin(a) * 12}, 2, edge);
                }
                line(23, side * 12, 12, 63, side * 15, 3, 4, wood);
            }
            sheet(-12, -8, 15, 18, 14);
            line(10, 4, 16, 25, 20, 5, 3, red);
        }
        else if (site.id == "mark")
        {
            box(-8, -8, 16, 16, 6, stone);
            line(0, 0, 6, 0, 0, 35, 5, wood);
            r.Quad(p(-14, 0, 24), p(10, 0, 24), p(17, 0, 29), p(-14, 0, 33), timber);
            line(-8, 0, 28, 6, 0, 28, 2, paper);
            line(3, 0, 25, 6, 0, 28, 2, paper);
            line(0, 0, 21, 9, 0, 15, 3, red);
        }
        else if (site.id == "belonging")
        {
            const Point bag = p(0, 0, 7);
            r.Ellipse(bag.x, bag.y, 15, 10, Color(.37f, .29f, .48f));
            r.Line({bag.x - 8, bag.y - 6}, {bag.x + 8, bag.y + 3}, 2, paper);
            r.Ellipse(bag.x + 9, bag.y - 5, 4, 4, red);
            line(-8, 4, 2, -18, 12, 1, 3, red);
            sheet(7, 5, 2, 9, 7);
        }
        else if (site.id == "grave")
        {
            box(-19, -15, 38, 30, 7, stone);
            box(-12, -9, 24, 18, 16, stone);
            box(-8, -5, 16, 10, 48, stone);
            for (int i = 0; i < 5; ++i)
            {
                line(-2, 5, 39 - i * 5, 3, 5, 37 - i * 5, 1, ink);
            }
            line(-6, 5, 45, 1, 5, 32, 1, ink);
            for (int i = 0; i < 3; ++i)
            {
                line(-12 + i * 4, 17, 1, -12 + i * 4, 17, 14, 1, wood);
            }
            const Point bowl = p(10, 17, 4);
            r.Ellipse(bowl.x, bowl.y, 6, 3, metal);
        }
        else if (site.id == "gar_court")
        {
            for (int side = -1; side <= 1; side += 2)
            {
                box(-5, side * 48 - 9, 10, 18, 8, stone);
                box(-3, side * 48 - 4, 6, 8, 70, timber);
                r.Quad(p(0, side * 48, 65),
                       p(0, side * 18, 62),
                       p(0, side * 18, 35),
                       p(0, side * 48, 34),
                       red);
                line(0, side * 36, 57, 0, side * 26, 42, 2, paper);
            }
            line(0, -52, 73, 0, 52, 73, 6, edge);
        }
        else if (site.id == "gar_index" || site.id == "gar_external" || site.id == "gar_ledger" ||
                 site.id == "gar_copy")
        {
            desk();
            box(-22, -36, 14, 14, 32, metal);
            sheet(-4, -32, 27, 22, 15);
            sheet(1, -17, 27, 17, 9);
            line(2, -28, 28, 15, -22, 28, 2, collected ? metal : red);
            lantern(29, -25);
            if (site.id == "gar_copy")
                box(-27, -8, 20, 16, 8, timber);
        }
        else if (site.id == "lab_pipe_a" || site.id == "lab_pipe_b" ||
                 site.id == "lab_power_a" || site.id == "lab_power_b" ||
                 site.id == "op_pipe_a" || site.id == "op_pipe_b" || site.id == "op_support_relay" ||
                 site.id == "final_pipe_a" || site.id == "final_pipe_b")
        {
            box(-24, -24, 48, 48, 9, metal);
            box(-14, -14, 28, 28, 52, Color(.36f, .40f, .45f));
            const Color signal = collected ? Color(.24f, .34f, .32f) : Color(.86f, .31f, .43f);
            for (int i = -1; i <= 1; ++i)
            {
                line(i * 9, -16, 12, i * 9, -16, collected ? 22 : 61, 5, signal);
                line(i * 9, -16, 12, i * 9, -30, 3, 3, metal);
            }
            const auto head = p(0, 0, 56);
            r.Ellipse(head.x, head.y, 11, 5, signal);
        }
        else if (site.id == "lab_separator" || site.id == "lab_access" || site.id == "op_separate" || site.id == "final_separator")
        {
            box(-24, -20, 48, 40, 10, metal);
            box(-17, -12, 34, 24, 38, stone);
            const Color signal = collected ? Color(.48f, .91f, .63f) : Color(.96f, .60f, .23f);
            r.Quad(p(-14, -14, 31), p(14, -14, 31), p(14, 9, 42), p(-14, 9, 42), ink);
            for (int i = 0; i < 4; ++i)
                line(-9, -10 + i * 4., 34 + i * 1.5, 9, -10 + i * 4., 34 + i * 1.5, 2, signal);
        }
        else if (site.id == "lab_return_device")
        {
            box(-42, -25, 84, 50, 10, metal);
            box(-33, -17, 66, 34, 13, Color(.39f, .49f, .47f));
            for (int side = -1; side <= 1; side += 2)
            {
                box(side * 41 - 7, -8, 14, 16, 64, stone);
                line(side * 41, 0, 65, side * 25, 0, 83, 6, metal);
                line(side * 25, 0, 83, 0, 0, 90, 5, metal);
                line(side * 33, 0, 62, side * 17, 0, 76, 3, Color(.37f, .83f, .65f));
            }
            const auto glow = p(0, 0, 18);
            r.Ellipse(glow.x, glow.y, 22, 7, Color(.30f, .71f, .58f, .68f));
        }
        else if (site.id == "lab_memory" || site.id == "lab_core" || site.id == "final_core")
        {
            const float scale = site.id == "lab_core" || site.id == "final_core" ? 1.8f : 1.f;
            box(-24 * scale, -18 * scale, 48 * scale, 36 * scale, 8, metal);
            const Color light = site.id == "lab_core" || site.id == "final_core" ? Color(.88f, .28f, .51f) : Color(.58f, .89f, 1.f);
            r.Triangle(p(-15 * scale, 0, 25), p(0, 0, 60 * scale), p(15 * scale, 0, 25), light);
            r.Triangle(p(-15 * scale, 0, 25), p(15 * scale, 0, 25), p(0, 0, 9), Color(.28f, .36f, .44f));
            const auto gleam = p(0, 0, 31 * scale);
            r.Ellipse(gleam.x, gleam.y, 5 * scale, 5 * scale, Color(1.f, .90f, .91f));
        }
        else if (site.id == "lab_evacuation" || site.id == "op_defense" || site.id == "final_safe")
        {
            const Color signal = collected ? Color(.65f, .93f, .45f) : Color(.39f, .78f, .86f);
            for (int i = 0; i < 24; ++i)
            {
                const double a = i * 6.2831853 / 24, b = (i + 1) * 6.2831853 / 24;
                r.Line(p(std::cos(a) * 72, std::sin(a) * 72, 2), p(std::cos(b) * 72, std::sin(b) * 72, 2), 3, signal);
            }
        }
        else if (site.id == "lab_exit" || site.id == "op_exit" || site.id == "op_gate" ||
                 site.id == "op_final_gate" || site.id == "op_central_return")
        {
            for (int side = -1; side <= 1; side += 2)
                box(side * 46 - 8, -12, 16, 24, 84, metal);
            line(-58, 0, 87, 58, 0, 87, 8, stone);
            line(-39, 0, 75, 39, 0, 75, 3, Color(.46f, .83f, .72f));
        }
        else if (site.id == "op_sibling_mark")
        {
            box(-30, -12, 60, 24, 36, stone);
            line(-18, -13, 14, -5, -13, 29, 3, paper);
            line(-5, -13, 29, 9, -13, 14, 3, paper);
            line(14, -13, 13, 23, -13, 25, 3, paper);
        }
        else if (site.id.compare(0, 11, "final_name_") == 0 || site.id.compare(0, 11, "final_seal_") == 0 ||
                 site.id.compare(0, 13, "final_anchor_") == 0)
        {
            box(-28, -24, 56, 48, 10, stone);
            box(-12, -10, 24, 20, 58, edge);
            const Color light = collected ? Color(.30f, .68f, .56f) : Color(.92f, .32f, .55f);
            for (int i = 0; i < 3; ++i)
                line(-10, -11, 20 + i * 12, 10, -11, 31 + i * 12, 2, light);
            const auto orb = p(0, 0, 67);
            r.Ellipse(orb.x, orb.y, 7, 5, light);
        }
        else if (site.kind == StoryLayout::Kind::Evidence &&
                 (site.id.compare(0, 4, "lab_") == 0 || site.id.compare(0, 3, "op_") == 0 || site.id.compare(0, 6, "final_") == 0))
        {
            box(-28, -20, 56, 40, 25, metal);
            r.Quad(p(-19, -13, 26), p(19, -13, 26), p(19, 13, 26), p(-19, 13, 26), paper);
            for (int row = 0; row < 4; ++row)
                line(-14, -9 + row * 6, 27, 14, -9 + row * 6, 27, 1.4f, ink);
            if (site.id == "lab_body_plan" || site.id == "lab_seven_plan")
                for (int mark = 0; mark < 5; ++mark)
                    line(-12 + mark * 6, -11, 28, -12 + mark * 6, 11, 28, 1.2f, Color(.4f, .50f, .65f));
        }
        else if (site.id == "city_grain")
        {
            box(-26, -17, 52, 34, 5, timber);
            for (int i = -1; i <= 1; ++i)
            {
                const auto base = p(i * 14, 0, 15 + (i == 0 ? 8 : 0));
                r.Ellipse(base.x, base.y, 13, 15, Color(.72f, .58f, .35f));
                r.Ellipse(base.x, base.y - 12, 6, 3, paper);
            }
        }
        else if (site.id == "city_oven" || site.id == "city_insignia")
        {
            box(-22, -16, 44, 32, 14, timber);
            if (site.id == "city_oven")
            {
                line(-14, 0, 17, 14, 0, 17, 7, metal);
                line(-14, 0, 17, -14, 8, 25, 5, edge);
                line(14, 0, 17, 14, 8, 25, 5, edge);
            }
            else
            {
                r.Quad(p(-10, -8, 17), p(10, -8, 17), p(10, 8, 17), p(-10, 8, 17), Color(.8f, .69f, .30f));
                line(-6, 0, 19, 6, 0, 19, 2, edge);
                line(0, -5, 19, 0, 5, 19, 2, edge);
            }
        }
        else if (site.id == "city_portrait")
        {
            box(-16, -12, 32, 24, 5, stone);
            line(-20, 0, 6, -14, 0, 64, 5, timber);
            line(20, 0, 6, 14, 0, 64, 5, timber);
            r.Quad(p(-24, 0, 70), p(24, 0, 70), p(24, 0, 24), p(-24, 0, 24), edge);
            r.Quad(p(-19, -1, 65), p(19, -1, 65), p(19, -1, 29), p(-19, -1, 29), paper);
            const auto head = p(0, -2, 53);
            r.Ellipse(head.x, head.y, 7, 9, Color(.50f, .48f, .60f));
            r.Triangle(p(-15, -2, 30), p(0, -2, 49), p(15, -2, 30), ink);
        }
        else if (site.id == "city_mark")
        {
            box(-24, -10, 48, 20, 50, stone);
            line(-12, -12, 31, 7, -12, 40, 3, Color(.92f, .82f, .50f));
            line(-8, -12, 25, 15, -12, 30, 3, Color(.92f, .82f, .50f));
        }
        else if (site.id.compare(0, 12, "city_anchor_") == 0)
        {
            box(-22, -18, 44, 36, 8, stone);
            for (int side = -1; side <= 1; side += 2)
                box(side * 15 - 4, -7, 8, 14, collected ? 22 : 69, timber);
            r.Quad(p(-13, -9, 16), p(13, -9, 16), p(13, -9, collected ? 22 : 64),
                   p(-13, -9, collected ? 22 : 64), collected ? metal : Color(.29f, .66f, .75f));
            if (!collected) line(-10, -10, 61, 10, -10, 19, 2, Color(.70f, .9f, .96f));
        }
        else if (site.id == "city_facility")
        {
            for (int side = -1; side <= 1; side += 2)
            {
                box(side * 57 - 12, -15, 24, 30, 94, stone);
                lantern(side * 82, 5);
            }
            line(-70, 0, 96, 70, 0, 96, 10, metal);
            for (int i = -4; i <= 4; ++i)
                if (!collected) line(i * 12., -2, 5, i * 12., -2, 86, 4, metal);
            const auto core = p(0, 0, 76);
            r.Ellipse(core.x, core.y, 7, 7, collected ? Color(.48f, 1.f, .75f) : red);
        }
        else if (site.id == "city_arrivals" || site.id == "city_room" ||
                 site.id == "city_disaster" || site.id == "city_manifest")
        {
            box(-26, -17, 52, 34, 24, timber);
            box(-20, -12, 40, 24, 3, paper);
            r.Quad(p(-18, -10, 26), p(18, -10, 26), p(18, 10, 26), p(-18, 10, 26), paper);
            for (int row = 0; row < 4; ++row)
                line(-13, -7 + row * 4., 27, 11, -7 + row * 4., 27, 1.2f, ink);
            lantern(32, -10);
        }
        else if (site.id == "city_gate")
        {
            for (int side = -1; side <= 1; side += 2)
            {
                box(side * 76 - 19, -18, 38, 36, 12, stone);
                box(side * 76 - 12, -12, 24, 24, 103, stone);
                box(side * 76 - 16, -16, 32, 32, 8, edge);
                lantern(side * 112, 15);
            }
            r.Quad(p(-102, -18, 104), p(102, -18, 104), p(112, 18, 104), p(-112, 18, 104), ink);
            r.Triangle(p(-112, 18, 104), p(0, 18, 135), p(112, 18, 104), metal);
            line(-88, 0, 88, 88, 0, 88, 7, timber);
            r.Quad(p(-24, 0, 85), p(24, 0, 85), p(24, 0, 62), p(-24, 0, 62), edge);
            for (int i = -1; i <= 1; ++i)
                line(i * 13, 0, 80, i * 13, 0, 69, 2, paper);
        }
        else if (site.id == "shrine_gate")
        {
            for (int i = -1; i <= 1; i += 2)
            {
                box(i * 34 - 8, -8, 16, 16, 10, stone);
                box(i * 34 - 4, -4, 8, 8, 60, red);
            }
            line(-48, 0, 68, 48, 0, 68, 7, edge);
            line(-42, 0, 59, 42, 0, 59, 5, red);
            line(0, 0, 59, 0, 0, 52, 3, timber);
            const Point bell = p(0, 0, 43);
            r.Ellipse(bell.x, bell.y, 9, 11, metal);
            r.Ellipse(bell.x, bell.y + 8, 12, 3, collected ? stone : Color(.94f, .68f, .28f));
            lantern(-48, 10);
            lantern(48, 10);
        }
        else if (site.id == "shrine_frame_a" || site.id == "shrine_frame_b")
        {
            box(-22, -18, 44, 36, 5, stone);
            for (int i = -1; i <= 1; i += 2)
            {
                line(i * 18, -12, 5, i * 18, -12, collected ? 15 : 48, 5, wood);
                line(i * 18, 12, 5, i * 18, -12, collected ? 15 : 48, 3, timber);
            }
            line(-19, -12, collected ? 15 : 48, 19, -12, collected ? 15 : 48, 4, timber);
            if (!collected)
            {
                for (int i = -1; i <= 1; ++i)
                {
                    line(i * 11, -12, 45, i * 11, -12, 24, 5, Color(1.f, .72f, .27f));
                }
                line(-18, -12, 32, 18, -12, 32, 2, paper);
            }
        }
        else if (site.id == "shrine_ledger")
        {
            box(-24, -18, 48, 36, 8, stone);
            box(-19, -13, 38, 26, 15, timber);
            for (int i = -1; i <= 1; i += 2)
            {
                box(i * 23 - 3, -13, 6, 6, 66, wood);
            }
            line(-27, -10, 66, 27, -10, 66, 6, edge);
            r.Quad(p(-31, -23, 67), p(0, -14, 81), p(31, -23, 67), p(0, 7, 77), ink);
            line(0, -10, 66, 0, -10, 55, 3, metal);
            const Point bronze = p(0, -10, 41);
            r.Ellipse(bronze.x, bronze.y, 13, 15, Color(.34f, .39f, .29f));
            r.Ellipse(bronze.x, bronze.y + 11, 18, 5, Color(.54f, .53f, .33f));
            if (!collected)
            {
                sheet(-14, -8, 16, 28, 16);
                line(-6, -5, 17, 6, 5, 17, 2, red);
            }
        }
        else if (site.id == "order_barricade")
        {
            for (int i = -1; i <= 1; i += 2)
            {
                box(i * 24 - 8, -8, 16, 16, 7, stone);
                line(i * 24, 0, 7, i * 24, 0, 58, 4, wood);
            }
            line(-27, 0, 56, 27, 0, 56, 4, timber);
            r.Quad(p(-19, 0, 55), p(19, 0, 55), p(15, 0, 20), p(-17, 0, 24), red);
            line(-7, 0, 46, 7, 0, 31, 2, paper);
            line(-7, 0, 31, 7, 0, 46, 2, paper);
        }
        else if (site.id == "exit_ledger")
        {
            box(-24, -28, 48, 30, 8, stone);
            box(-18, -24, 36, 24, 17, stone);
            sheet(-15, -22, 18, 17, 16);
            sheet(3, -22, 18, 13, 16);
            line(0, -22, 19, 0, -6, 19, 2, red);
            lantern(-35, -15);
        }
        else if (site.id == "raen_exit")
        {
            box(-44, -43, 79, 20, 12, stone);
            box(-44, -48, 15, 24, 32, stone);
            box(20, -48, 15, 24, 32, stone);
            box(-44, -48, 79, 12, 40, stone);
            r.Quad(p(-29, -35, 13), p(20, -35, 13), p(20, -35, 33), p(-29, -35, 33), ink);
            r.Quad(
                p(-22, -31, 1), p(13, -31, 1), p(4, -5, 1), p(-27, -5, 1), Color(.19f, .31f, .31f));
        }
        else if (site.id == "warehouse_manifest")
        {
            box(-28, -23, 38, 27, 26, wood);
            box(12, -14, 26, 20, 16, timber);
            line(-22, 4, 1, -22, 4, 27, 3, edge);
            line(4, 4, 1, 4, 4, 27, 3, edge);
            sheet(-21, -18, 27, 23, 16);
            line(-8, -10, 28, 0, -3, 28, 2, red);
            line(-8, -3, 28, 0, -10, 28, 2, red);
        }
        else if (site.id == "order_seal_fragment")
        {
            box(-24, -18, 48, 34, 8, stone);
            box(-17, -11, 34, 22, 13, ink);
            sheet(3, -7, 14, 13, 12);
            if (!fragmentCollected)
            {
                r.Triangle(p(-13, 2, 14), p(-4, -7, 21), p(0, 2, 14), Color(.74f, .46f, .23f));
                r.Triangle(p(-4, -7, 21), p(2, -6, 14), p(0, 2, 14), Color(.42f, .21f, .14f));
            }
        }
        else if (site.id == "seal" || site.id == "relic")
        {
            if (site.id == "relic")
            {
                box(-28, -23, 56, 46, 6, stone);
                box(-22, -18, 44, 36, 13, stone);
                box(-15, -12, 30, 24, 23, stone);
                lantern(-34, -18);
                lantern(34, -18);
            }
            if (site.id == "seal")
            {
                // Keep the story clue on the wall and leave the floor unobstructed.
                const double wall = CemeteryRoom::Bounds().y + 1 - at.y;
                for (int i = 0; i < 4; ++i)
                {
                    line(-12 + i * 8, wall, 23, 10 - i * 7, wall, 57, 2, red);
                }
                line(-17, wall, 24, 17, wall, 24, 2, ink);
                line(-17, wall, 57, 17, wall, 57, 2, ink);
                if (CemeteryCleared())
                {
                    // Small fragments rest at the wall foot, without a raised platform.
                    if (!collected)
                    {
                        for (int i = 0; i < 2; ++i)
                        {
                            const double x = -9 + i * 17;
                            r.Triangle(p(x - 5, -20, 1),
                                       p(x + 2, -20, 13 - i * 3),
                                       p(x + 6, -20, 1),
                                       Color(.17f, .11f, .23f));
                            r.Triangle(p(x + 2, -20, 13 - i * 3),
                                       p(x + 6, -20, 1),
                                       p(x + 3, -14, 1),
                                       Color(.38f, .25f, .44f));
                            line(x, -20, 3, x + 2, -20, 9, 1, Color(.78f, .58f, .87f));
                        }
                    }
                }
            }
            else
            {
                r.Triangle(p(-10, 0, 27), p(0, 0, 62), p(13, 0, 35), Color(.19f, .12f, .26f));
                r.Triangle(p(0, 0, 62), p(13, 0, 35), p(4, 8, 28), Color(.37f, .24f, .45f));
                line(-7, 0, 36, 7, 0, 46, 2, Color(.64f, .45f, .78f));
                for (int i = -1; i <= 1; i += 2)
                {
                    line(i * 19, 4, 15, 0, 0, 38, 2, metal);
                }
            }
        }
        else if (site.id == "cell")
        {
            box(-27, -22, 54, 17, 8, stone);
            for (int i = -3; i <= 3; ++i)
            {
                line(i * 8, -18, 8, i * 8, -18, 62, 3, metal);
            }
            line(-27, -18, 62, 27, -18, 62, 5, edge);
            line(-27, -18, 12, 27, -18, 12, 4, edge);
            for (int side = -1; side <= 1; side += 2)
            {
                for (int link = 0; link < 5; ++link)
                {
                    const Point c = p(side * (15 - link), -10 + link * 3, 37 - link * 5);
                    r.Ellipse(c.x, c.y, 3, 4, metal);
                    r.Ellipse(c.x, c.y, 1.5f, 2, edge);
                }
                const Point cuff = p(side * 10, 5, 9);
                r.Ellipse(cuff.x, cuff.y, 7, 5, metal);
                r.Ellipse(cuff.x, cuff.y, 4, 3, edge);
            }
            line(6, 1, 10, 14, 9, 10, 1, red);
            line(6, 9, 10, 14, 1, 10, 1, red);
            sheet(-8, 7, 1, 16, 11);
        }
        else if (site.id == "room")
        {
            box(-20, -14, 40, 28, 20, wood);
            r.Quad(p(-20, -14, 21), p(20, -14, 21), p(20, -22, 40), p(-20, -22, 40), timber);
            for (int side = -1; side <= 1; side += 2)
            {
                line(side * 13, -14, 22, side * 13, 14, 22, 3, metal);
            }
            sheet(-14, -7, 22, 16, 12);
            const Point cloth = p(9, 2, 23);
            r.Ellipse(cloth.x, cloth.y, 9, 5, Color(.37f, .29f, .48f));
            line(-4, 14, 16, 4, 14, 16, 3, metal);
        }
        else if (site.id == "ledger" || site.id == "field_record")
        {
            desk();
            sheet(-19, -32, 28, 18, 17);
            sheet(0, -32, 28, 18, 17);
            line(-1, -32, 29, -1, -15, 29, 2, red);
            const Point pot = p(20, -21, 30);
            r.Ellipse(pot.x, pot.y, 4, 3, ink);
            line(13, -16, 29, 24, -30, 32, 2, edge);
            if (site.id == "field_record")
            {
                line(-23, -35, 26, -23, -35, 61, 4, wood);
                line(23, -35, 26, 23, -35, 61, 4, wood);
                line(-23, -35, 61, 23, -35, 61, 4, wood);
                for (int i = -1; i <= 1; ++i)
                {
                    sheet(i * 13 - 4, -34, 46, 8, 12);
                }
            }
            else
            {
                line(6, -27, 29, 14, -19, 29, 2, red);
                line(6, -19, 29, 14, -27, 29, 2, red);
                box(27, -31, 20, 18, 17, wood);
                sheet(29, -28, 18, 15, 11);
            }
        }
        else if (site.id == "merchant" && !merchantModel.Ready())
        {
            desk();
            for (int i = 0; i < 4; ++i)
            {
                const Point goods = p(-15 + i * 10, -22, 32);
                r.Ellipse(goods.x, goods.y, 5, 6, i % 2 ? red : paper);
            }
            line(-27, -36, 0, -27, -36, 66, 4, wood);
            line(27, -36, 0, 27, -36, 66, 4, wood);
            r.Quad(p(-32, -40, 66),
                   p(32, -40, 66),
                   p(32, -9, 58),
                   p(-32, -9, 58),
                   Color(.28f, .34f, .28f));
            for (int i = -2; i <= 2; ++i)
            {
                line(i * 12, -40, 67, i * 12, -9, 59, 2, paper);
            }
        }
        else if (site.id == "smith")
        {
            box(-27, -32, 24, 22, 24, stone);
            const Point fire = p(-15, -20, 27);
            r.Ellipse(fire.x, fire.y, 10, 5, Color(.92f, .36f, .10f));
            if (!smithModel.Ready())
            {
                box(4, -28, 22, 17, 20, wood);
                r.Quad(p(0, -30, 30), p(29, -30, 30), p(25, -10, 30), p(6, -10, 30), metal);
                line(8, -21, 20, 8, -21, 29, 9, metal);
                line(15, -20, 31, 28, -12, 31, 3, wood);
                line(26, -15, 32, 30, -9, 32, 6, metal);
            }
        }
        else if (site.id == "sealer" && !sealerModel.Ready())
        {
            desk();
            sheet(-18, -31, 28, 30, 16);
            lantern(30, -25);
            for (int i = -1; i <= 1; ++i)
            {
                line(i * 8, -18, 29, i * 8 + 4, -27, 29, 2, red);
            }
        }
        else if (site.id.compare(0, 5, "raen_") == 0)
        {
            lantern(-25, -20);
            box(15, -25, 17, 16, 12, wood);
            sheet(17, -23, 13, 12, 11);
        }
        else if (site.id == "parent" || site.id == "sibling")
        {
            box(-22, -24, 44, 14, 11, wood);
            const Point basket = p(16, -17, 17);
            r.Ellipse(basket.x, basket.y, 9, 6, timber);
            for (int i = -2; i <= 2; ++i)
            {
                r.Line({basket.x + i * 3, basket.y - 4}, {basket.x + i * 3, basket.y + 4}, 1, edge);
            }
        }
        else if (site.id == "child")
        {
            const Point ball = p(18, -10, 5);
            r.Ellipse(ball.x, ball.y, 6, 6, red);
            r.Line({ball.x - 5, ball.y}, {ball.x + 5, ball.y}, 1, paper);
            line(-18, -12, 1, -6, -12, 1, 2, paper);
            line(-12, -17, 1, -12, -6, 1, 2, paper);
        }
        else if (site.id == "stranger")
        {
            const Point pack = p(-20, -20, 8);
            r.Ellipse(pack.x, pack.y, 12, 10, wood);
            line(-21, -21, 4, -31, -27, 51, 3, timber);
            sheet(-15, -20, 12, 8, 9);
        }
        r.EndCachedMesh();
    }
    r.DrawCachedMesh(key, origin);
    if (site.id == "city_portrait" && storyNpcSheets[5].Ready())
        storyNpcSheets[5].DrawPortrait(r, Screen(at.x, at.y, 48), 29, 34, Color(.85f, .83f, .74f));
}
