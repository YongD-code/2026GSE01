// Included inside Prototype. Read-only telemetry; no second world simulation.
Monitoring::Publisher monitorPublisher;
std::chrono::steady_clock::time_point nextMonitorUpdate;
unsigned long long monitorSequence = 0;
const std::string monitorSession =
    std::to_string(GetCurrentProcessId()) + "-" + std::to_string(Monitoring::Timestamp());

struct MonitoringSnapshot
{
    struct CityActor
    {
        const StoryLayout::Site* site;
        bool active, objective;
        WorldPoint position;
    };
    std::vector<CityActor> cityActors;
    std::array<const StoryLayout::Site*, StoryLayout::NpcCount> activeStory{};
    std::array<WorldPoint, StoryLayout::NpcCount> storyPositions{};
    std::array<bool, StoryLayout::NpcCount> storyObjectives{};
    Population population;
    Chapter chapter;
    std::vector<LevelOne::Enemy> enemies;
    std::array<NpcAppearance::Definition, StoryLayout::NpcCount> appearances;
    WorldPoint player;
    float health = 0;
    bool inWorld = false, controlling = false, dialoguePending = false, controlsActive = false;
    int talkingResident = -1, nearbyResidentId = -1;
    const StoryLayout::Site* nearby = nullptr;
    const char* mode = "title";
    std::string speaker, objective, session;
    unsigned long long sequence = 0;
    long long timestamp = 0;
};

void PublishMonitoring()
{
    const auto& settings = monitorPublisher.Settings();
    if (!settings.enabled)
    {
        return;
    }
    const auto now = std::chrono::steady_clock::now();
    if (now < nextMonitorUpdate)
    {
        return;
    }
    nextMonitorUpdate = now + std::chrono::seconds(1);
    MonitoringSnapshot snapshot;
    snapshot.inWorld = !titleScreen && !openingPlaying;
    snapshot.mode = openingPlaying                                           ? "opening"
                    : titleScreen                                            ? "title"
                    : levelOne.Dead()                                        ? "dead"
                    : (pauseMenu || journal || slotMode != SlotMode::Closed) ? "paused"
                    : (dialoguePending || chapter.choicePending)             ? "dialogue"
                                                                             : "playing";
    snapshot.population.people = population.people;
    snapshot.population.society = population.society;
    snapshot.chapter = chapter;
    snapshot.enemies = levelOne.enemies;
    snapshot.player = player;
    snapshot.health = levelOne.health;
    snapshot.controlling = controlling;
    snapshot.dialoguePending = dialoguePending;
    snapshot.controlsActive = ControlsActive();
    snapshot.talkingResident = talkingResident;
    snapshot.speaker = speaker;
    snapshot.session = monitorSession;
    snapshot.sequence = ++monitorSequence;
    snapshot.timestamp = Monitoring::Timestamp();
    snapshot.nearby = snapshot.inWorld ? NearbyStory() : nullptr;
    for (const auto& site : StoryLayout::Sites())
    {
        if (site.kind == StoryLayout::Kind::Evidence) continue;
        const bool special = site.id.compare(0, 5, "city_") == 0 || site.id.compare(0, 4, "lab_") == 0 ||
            site.id.compare(0, 3, "op_") == 0 || (site.id.compare(0, 6, "final_") == 0 && site.id != "final_sibling");
        const bool active = snapshot.inWorld && StoryVisible(site);
        if (special)
            snapshot.cityActors.push_back({&site, active, IsStoryObjective(&site), StoryPosition(site)});
        else if (active && site.spriteIndex >= 0 && site.spriteIndex < StoryLayout::NpcCount &&
                 !snapshot.activeStory[site.spriteIndex])
        {
            const int i = site.spriteIndex;
            snapshot.activeStory[i] = &site;
            snapshot.storyPositions[i] = StoryPosition(site);
            snapshot.storyObjectives[i] = IsStoryObjective(&site);
        }
    }
    if (snapshot.inWorld && !snapshot.nearby && snapshot.controlsActive)
    {
        if (const auto* resident = NearbyResident())
            snapshot.nearbyResidentId = resident->id;
    }
    if (const auto* quest = chapter.Current())
        snapshot.objective = StoryObjectiveText(*quest);
    for (int index = 0; index < StoryLayout::NpcCount; ++index)
        snapshot.appearances[index] = models.npcDirect
                                          ? models.catalog.Story(index, NpcAppearance::Story(index))
                                          : NpcAppearance::Story(index);
    monitorPublisher.Submit([snapshot = std::move(snapshot), settings]()
                            {
                                return SerializeMonitoring(snapshot, settings);
                            });
}

static std::string SerializeMonitoring(const MonitoringSnapshot& snapshot,
                                       const Monitoring::Config& settings)
{
    const auto& population = snapshot.population;
    const auto& chapter = snapshot.chapter;
    const bool inWorld = snapshot.inWorld;
    const bool controlling = snapshot.controlling;
    const bool dialoguePending = snapshot.dialoguePending;
    const int talkingResident = snapshot.talkingResident;
    const auto& speaker = snapshot.speaker;
    const auto& player = snapshot.player;
    const auto* nearby = snapshot.nearby;
    constexpr int RegionCount = World::VillageCount + 8;
    std::array<const char*, RegionCount> regionIds, regionNames;
    for (int village = 0; village < World::VillageCount; ++village)
    {
        regionIds[village] = World::VillageId(village);
        regionNames[village] = World::VillageName(village);
    }
    const char* areaIds[] = {"outskirts", "ruins", "chapel", "wilderness", "dead_city", "research_lab", "seven_mark_operation", "final_memory"};
    const char* areaNames[] = {"마을 외곽·묘역", "폐허·감금 시설", "예배당", "야외 탐험 구역", "죽은 자의 도시", "지하 연구시설", "칠흔 작전 거점", "최종 기억 세계"};
    for (int area = 0; area < 8; ++area)
    {
        regionIds[World::VillageCount + area] = areaIds[area];
        regionNames[World::VillageCount + area] = areaNames[area];
    }
    auto regionOf = [](WorldPoint p)
    {
        if (World::CityReserved(p)) return World::VillageCount + 4;
        if (World::LabReserved(p)) return World::VillageCount + 5;
        if (World::FinalReserved(p)) return World::VillageCount + 7;
        if (World::OperationReserved(p)) return World::VillageCount + 6;
        if (const auto* room = StoryRoom::At(p))
        {
            if (room->encounter == StoryEncounter::MirrorFaces) return World::VillageCount + 4;
            if (room->encounter == StoryEncounter::FailedHeir || room->encounter == StoryEncounter::MemoryKing)
                return World::VillageCount + 5;
            if (room->encounter == StoryEncounter::WarRelay || room->encounter == StoryEncounter::RemoteAvatar)
                return World::VillageCount + 6;
            if (room->encounter == StoryEncounter::Mazak || room->encounter == StoryEncounter::NameEater)
                return World::VillageCount + 7;
        }
        const int village = World::VillageAt(p);
        if (village >= 0)
        {
            return village;
        }
        if (p.x >= 512 && p.x <= 3500 && p.y >= -450 && p.y <= 400)
        {
            return World::VillageCount + (p.x < 1500 ? 0 : p.x < 2800 ? 1 : 2);
        }
        return World::VillageCount + 3;
    };
    auto position = [](WorldPoint p)
    {
        if (!std::isfinite(p.x) || !std::isfinite(p.y))
        {
            return std::string("null");
        }
        std::ostringstream value;
        value.imbue(std::locale::classic());
        value << "{\"x\":" << p.x << ",\"y\":" << p.y << '}';
        return value.str();
    };
    auto number = [](float value)
    {
        return std::isfinite(value) ? std::to_string(value) : std::string("null");
    };
    auto partIndices = [](const NpcAppearance::Definition& appearance)
    {
        const auto& p = appearance.partIndices;
        return "{\"body\":" + std::to_string(p[0]) + ",\"hair\":" + std::to_string(p[1]) +
               ",\"outfit\":" + std::to_string(p[2]) + ",\"accessory\":" + std::to_string(p[3]) +
               "}";
    };
    int activeNpc = 0, alive = 0, alerted = 0, weak = 0;
    int regionNpc[RegionCount] = {}, regionMonsters[RegionCount] = {},
        regionAlert[RegionCount] = {};
    int npcWorking = 0, npcHunting = 0, npcRecovering = 0, npcGold = 0, npcKills = 0;
    // Resolve ownership once per snapshot instead of searching all residents for every house.
    std::array<int, VillageLayout::HomeCount> houseOwners;
    houseOwners.fill(-1);
    std::fill_n(houseOwners.begin(), VillageLayout::StoryResidents, -2);
    std::array<int, World::VillageCount> residents = {}, reservedHomes = {}, vacantHomes = {};
    residents[0] = VillageLayout::StoryResidents;
    for (const auto& npc : population.people)
    {
        if (npc.district >= 0 && npc.district < World::VillageCount)
        {
            ++residents[npc.district];
        }
        if (npc.migrationVillage >= 0 && npc.migrationVillage < World::VillageCount)
        {
            ++reservedHomes[npc.migrationVillage];
        }
        for (int home : {npc.houseId, npc.reservedHouse})
        {
            if (home >= 0 && home < VillageLayout::HomeCount && houseOwners[home] == -1)
            {
                houseOwners[home] = npc.id;
            }
        }
    }
    for (const auto& house : VillageLayout::Houses())
    {
        vacantHomes[house.village] += houseOwners[house.id] == -1;
    }
    const auto* quest = chapter.Current();
    std::ostringstream npcs, monsters;
    npcs.imbue(std::locale::classic());
    monsters.imbue(std::locale::classic());
    for (int index = 0; index < StoryLayout::NpcCount; ++index)
    {
        const StoryLayout::Site* active = snapshot.activeStory[index];
        const WorldPoint activePosition = snapshot.storyPositions[index];
        const StoryLayout::Site* first = nullptr;
        for (const auto& site : StoryLayout::Sites())
        {
            if (site.kind == StoryLayout::Kind::Evidence || site.spriteIndex != index ||
                site.id.compare(0, 5, "city_") == 0 || site.id.compare(0, 4, "lab_") == 0 || site.id.compare(0, 3, "op_") == 0 ||
                site.id.compare(0, 6, "final_") == 0)
            {
                continue;
            }
            if (!first)
            {
                first = &site;
            }
            if (first) break;
        }
        if (index)
        {
            npcs << ',';
        }
        const bool objective = active && snapshot.storyObjectives[index];
        const bool speaking = active && dialoguePending && speaker == active->name;
        const char* status = !inWorld                                                ? "waiting"
                             : speaking                                              ? "talking"
                             : active                                                ? "present"
                             : (index == 0 && chapter.step >= chapter.Index("P001")) ? "missing"
                                                                                     : "inactive";
        npcs << "{\"id\":" << Monitoring::Quote(StoryLayout::NpcSprites()[index].id)
             << ",\"name\":" << Monitoring::Quote(first ? first->name : "미등록 NPC")
             << ",\"part_indices\":"
             << partIndices(snapshot.appearances[index])
             << ",\"status\":" << Monitoring::Quote(status)
             << ",\"active\":" << (active ? "true" : "false")
             << ",\"home_region\":" << Monitoring::Quote(World::VillageId(0))
             << ",\"home_id\":" << Monitoring::Quote("home-" + std::to_string(index))
             << ",\"home_address\":" << Monitoring::Quote(VillageLayout::Address(index))
             << ",\"health\":null,\"quest_target\":" << (objective ? "true" : "false")
             << ",\"interactable\":"
             << (active && active == nearby && !controlling && snapshot.controlsActive ? "true" : "false")
             << ",\"site_id\":" << (active ? Monitoring::Quote(active->id) : "null")
             << ",\"position\":" << (active ? position(activePosition) : "null") << ",\"region\":"
             << (active ? Monitoring::Quote(regionIds[regionOf(activePosition)]) : "null") << '}';
        if (active)
        {
            ++activeNpc;
            ++regionNpc[regionOf(activePosition)];
        }
    }
    for (const auto& entry : snapshot.cityActors)
    {
        const auto& site = *entry.site;
        const int region = regionOf(entry.position);
        if (entry.active)
        {
            ++activeNpc;
            ++regionNpc[region];
        }
        npcs << ",{\"id\":" << Monitoring::Quote(site.id)
             << ",\"name\":" << Monitoring::Quote(site.name)
             << ",\"kind\":" << Monitoring::Quote(site.kind == StoryLayout::Kind::Spirit ? "neutral_spirit" : "story")
             << ",\"part_indices\":" << partIndices(site.appearance)
             << ",\"status\":" << Monitoring::Quote(entry.active ? (dialoguePending && speaker == site.name ? "talking" : "present") : "inactive")
             << ",\"active\":" << (entry.active ? "true" : "false")
             << ",\"home_region\":" << Monitoring::Quote(regionIds[region])
             << ",\"home_id\":null,\"home_address\":\"피난처\",\"health\":null"
             << ",\"quest_target\":" << (entry.active && entry.objective ? "true" : "false")
             << ",\"interactable\":" << (entry.active && &site == nearby && !controlling && snapshot.controlsActive ? "true" : "false")
             << ",\"site_id\":" << (entry.active ? Monitoring::Quote(site.id) : "null")
             << ",\"position\":" << (entry.active ? position(entry.position) : "null")
             << ",\"region\":" << (entry.active ? Monitoring::Quote(regionIds[region]) : "null") << '}';
    }
    for (const auto& npc : population.people)
    {
        npcs << ',';
        const int region = regionOf(npc.position);
        const bool speaking = inWorld && dialoguePending && talkingResident == npc.id;
        if (inWorld)
        {
            ++activeNpc;
            ++regionNpc[region];
            npcWorking += !speaking &&
                          (npc.action == Population::Working || npc.action == Population::Trading);
            npcHunting += !speaking &&
                          (npc.action == Population::Hunting || npc.action == Population::Fighting);
            npcRecovering += !speaking && npc.action == Population::Recovering;
            npcGold += npc.gold;
            npcKills += npc.kills;
        }
        npcs << "{\"id\":" << Monitoring::Quote("resident-" + std::to_string(npc.id))
             << ",\"name\":" << Monitoring::Quote(Population::Name(npc.id))
             << ",\"part_indices\":" << partIndices(npc.appearance)
             << ",\"kind\":\"autonomous\",\"role\":"
             << Monitoring::Quote(Population::RoleId(npc.role))
             << ",\"role_name\":" << Monitoring::Quote(Population::RoleName(npc.role))
             << ",\"home_region\":" << Monitoring::Quote(World::VillageId(npc.district))
             << ",\"status\":"
             << Monitoring::Quote(!inWorld   ? "waiting"
                                  : speaking ? "talking"
                                             : Population::ActionId(npc.action))
             << ",\"active\":" << (inWorld ? "true" : "false")
             << ",\"health\":" << number(npc.health)
             << ",\"maximum\":100,\"stamina\":" << number(npc.stamina) << ",\"gold\":" << npc.gold
             << ",\"earned\":" << npc.earned << ",\"kills\":" << npc.kills
             << ",\"goods\":" << npc.goods
             << ",\"home_id\":" << Monitoring::Quote("home-" + std::to_string(npc.houseId))
             << ",\"home_address\":" << Monitoring::Quote(VillageLayout::Address(npc.houseId))
             << ",\"home_position\":" << position(npc.home)
             << ",\"personality\":" << Monitoring::Quote(Population::Personality(npc))
             << ",\"heard_news\":" << Monitoring::Quote(population.HeardNews(npc))
             << ",\"migrations\":" << npc.migrations << ",\"migrating_to\":"
             << (npc.migrationVillage >= 0
                     ? Monitoring::Quote(World::VillageId(npc.migrationVillage))
                     : "null")
             << ",\"mail_id\":"
             << (npc.mailId >= 0 ? Monitoring::Quote("letter-" + std::to_string(npc.mailId))
                                 : "null")
             << ",\"quest_target\":"
             << (quest && quest->trigger == "talk:resident-" + std::to_string(npc.id) ? "true"
                                                                                     : "false")
             << ",\"interactable\":" << (snapshot.nearbyResidentId == npc.id ? "true" : "false")
             << ",\"destination\":" << position(npc.destination)
             << ",\"position\":" << (inWorld ? position(npc.position) : "null")
             << ",\"region\":" << (inWorld ? Monitoring::Quote(regionIds[region]) : "null") << '}';
    }
    if (inWorld)
    {
        for (const auto& enemy : snapshot.enemies)
        {
            if (enemy.health <= 0)
            {
                continue;
            }
            if (alive++)
            {
                monsters << ',';
            }
            const int region = regionOf(enemy.position);
            ++regionMonsters[region];
            const bool fighting = enemy.alerted && !enemy.returning && !enemy.weakened;
            alerted += fighting ? 1 : 0;
            regionAlert[region] += fighting ? 1 : 0;
            weak += enemy.weakened ? 1 : 0;
            const std::string id = enemy.boss ? "boss-" + std::to_string(enemy.boss)
                                              : "camp-" + std::to_string(enemy.camp.first) + "-" +
                                                    std::to_string(enemy.camp.second) + "-" +
                                                    std::to_string(enemy.slot);
            monsters << "{\"id\":" << Monitoring::Quote(id) << ",\"type\":" << enemy.type
                     << ",\"disposition\":"
                     << Monitoring::Quote(SpiritCatalog::Get(enemy.type).disposition)
                     << ",\"gait\":"
                     << Monitoring::Quote(SpiritCatalog::Get(enemy.type).gait == 2   ? "quadruped"
                                          : SpiritCatalog::Get(enemy.type).gait == 1 ? "biped"
                                                                                     : "hover")
                     << ",\"boss\":" << enemy.boss << ",\"species_name\":"
                     << Monitoring::Quote(enemy.boss ? StoryEncounter::Get(enemy.boss).name
                                                     : SpiritCatalog::Get(enemy.type).name)
                     << ",\"health\":" << number(enemy.weakened ? 0.f : enemy.health)
                     << ",\"maximum\":" << number(enemy.maximum) << ",\"status\":"
                     << Monitoring::Quote(enemy.weakened    ? "remnant"
                                          : enemy.returning ? "returning"
                                          : fighting        ? "combat"
                                                            : "idle")
                     << ",\"position\":" << position(enemy.position)
                     << ",\"region\":" << Monitoring::Quote(regionIds[region]) << '}';
        }
    }
    std::ostringstream json;
    json.imbue(std::locale::classic());
    json << "{\"schema_version\":1,\"type\":\"world_snapshot\",\"game_id\":"
         << Monitoring::Quote(settings.gameId)
         << ",\"game_name\":" << Monitoring::Quote(settings.gameName)
         << ",\"source_id\":" << Monitoring::Quote(settings.sourceId)
         << ",\"session\":" << Monitoring::Quote(snapshot.session)
         << ",\"sequence\":" << snapshot.sequence << ",\"timestamp_ms\":" << snapshot.timestamp
         << ",\"mode\":" << Monitoring::Quote(snapshot.mode)
         << ",\"scope\":\"loaded_entities\",\"player\":{\"position\":" << position(player)
         << ",\"health\":" << number(snapshot.health)
         << ",\"controlling_spirit\":" << (controlling ? "true" : "false") << "},\"quest\":";
    if (inWorld && quest)
    {
        json << "{\"id\":" << Monitoring::Quote(quest->id)
             << ",\"title\":" << Monitoring::Quote(quest->title)
             << ",\"objective\":" << Monitoring::Quote(snapshot.objective) << '}';
    }
    else
    {
        json << "null";
    }
    json << ",\"counts\":{\"npc_registered\":" << StoryLayout::NpcCount + population.people.size() + snapshot.cityActors.size()
         << ",\"npc_active\":" << activeNpc
         << ",\"npc_autonomous\":" << (inWorld ? population.people.size() : 0)
         << ",\"npc_working\":" << npcWorking << ",\"npc_hunting\":" << npcHunting
         << ",\"npc_recovering\":" << npcRecovering << ",\"npc_gold\":" << npcGold
         << ",\"npc_kills\":" << npcKills << ",\"monsters_alive\":" << alive
         << ",\"monsters_combat\":" << alerted << ",\"monsters_weakened\":" << weak
         << "},\"regions\":[";
    for (int i = 0; i < RegionCount; ++i)
    {
        if (i)
        {
            json << ',';
        }
        json << "{\"id\":" << Monitoring::Quote(regionIds[i])
             << ",\"name\":" << Monitoring::Quote(regionNames[i])
             << ",\"kind\":" << Monitoring::Quote(i < World::VillageCount ? "village" : "area")
             << ",\"status\":"
             << Monitoring::Quote(!inWorld            ? "waiting"
                                  : regionAlert[i]    ? "combat"
                                  : regionMonsters[i] ? "monsters_present"
                                                      : "no_observed_threat")
             << ",\"npc_active\":" << regionNpc[i] << ",\"monsters_alive\":" << regionMonsters[i]
             << ",\"monsters_combat\":" << regionAlert[i]
             << ",\"coverage\":\"loaded_only\",\"npc_coverage\":\"complete\"";
        if (i < World::VillageCount)
        {
            int incoming = 0, known = 0;
            for (const auto& report : population.society.boards[i])
            {
                known += report.serial > 0;
            }
            for (const auto& letter : population.society.letters)
            {
                incoming += !letter.delivered && letter.to == i;
            }
            json << ",\"residents\":" << residents[i]
                 << ",\"houses\":" << VillageLayout::HomesPerVillage
                 << ",\"houses_occupied\":" << residents[i]
                 << ",\"houses_reserved\":" << reservedHomes[i]
                 << ",\"houses_vacant\":" << vacantHomes[i] << ",\"mail_in_transit\":" << incoming
                 << ",\"news_known\":" << known
                 << ",\"position\":" << position(World::Settlements()[i])
                 << ",\"post_office\":" << position(Population::PostOffice(i))
                 << ",\"half_size\":" << World::VillageHalfSize;
        }
        json << '}';
    }
    json << "],\"npcs\":[" << npcs.str() << "],\"monsters\":[" << monsters.str()
         << "],\"houses\":[";
    bool comma = false;
    for (const auto& house : VillageLayout::Houses())
    {
        if (comma)
        {
            json << ',';
        }
        comma = true;
        const int owner = houseOwners[house.id];
        const bool reserved = owner >= 0 && population.people[owner].houseId != house.id;
        json << "{\"id\":" << Monitoring::Quote("home-" + std::to_string(house.id))
             << ",\"village\":" << Monitoring::Quote(World::VillageId(house.village))
             << ",\"address\":" << Monitoring::Quote(VillageLayout::Address(house.id))
             << ",\"position\":" << position(house.entrance) << ",\"owner\":";
        if (owner == -2)
        {
            json << Monitoring::Quote(StoryLayout::NpcSprites()[house.id].id);
        }
        else if (owner >= 0)
        {
            json << Monitoring::Quote("resident-" + std::to_string(owner));
        }
        else
        {
            json << "null";
        }
        json << ",\"status\":"
             << Monitoring::Quote(reserved      ? "reserved"
                                  : owner == -1 ? "vacant"
                                                : "occupied")
             << '}';
    }
    json << "],\"letters\":[";
    comma = false;
    for (const auto& letter : population.society.letters)
    {
        if (comma)
        {
            json << ',';
        }
        comma = true;
        json << "{\"id\":" << Monitoring::Quote("letter-" + std::to_string(letter.id))
             << ",\"from\":" << Monitoring::Quote(World::VillageId(letter.from))
             << ",\"to\":" << Monitoring::Quote(World::VillageId(letter.to))
             << ",\"carrier\":" << Monitoring::Quote("resident-" + std::to_string(letter.carrier))
             << ",\"delivered\":" << (letter.delivered ? "true" : "false")
             << ",\"summary\":" << Monitoring::Quote(Population::NewsText(letter.news)) << '}';
    }
    json << "],\"roads\":[";
    comma = false;
    for (const auto& link : World::Connections())
    {
        if (comma)
        {
            json << ',';
        }
        comma = true;
        json << "{\"from\":" << Monitoring::Quote(World::VillageId(link.first))
             << ",\"to\":" << Monitoring::Quote(World::VillageId(link.second))
             << ",\"travel_seconds\":" << World::RoadTravelSeconds << '}';
    }
    json << "],\"society\":{\"elapsed_seconds\":" << population.society.clock
         << ",\"letters_delivered\":" << population.society.delivered
         << ",\"migrations\":" << population.society.migrations << "}}";
    return json.str();
}
