
#include "plasmid_api.h"
#include "generated/game_functions/world.h"
#include "generated/game_functions/creatures.h"
#include "generated/game_functions/sound.h"

const int SONG_INDEX = 15; // Vanilla songs use indices up to 14. Mods should use different indices to be compatible. A future Nucleus version will make them automatically use compatible indices.

void OnLoadSounds() {
    P::Next<void>();

    P::looping_sound new_song{};
    new_song.sound = P::load_ogg("data/sounds/player-death-musical-elements.ogg"); // Example uses the death music
    new_song.type = 1;
    new_song.pos = 0.0;
    new_song.lerp_rate = 1e-5f;
    new_song.loop_overlap = 0;
    new_song.start_points = nullptr; // I'm not sure what those are
    new_song.n_start_points = 0;
    new_song.ready = true;

    P::sounds->music_loop[SONG_INDEX] = new_song;
}

void OnInitBiomeTypes() {
    P::Next<void>();
    if (not P::IsThreadSafe()) {
        return;
    }

    P::biome_type* new_biome_type;

    // Here we define the biome type, which controls *HOW* it generates
    new_biome_type = P::new_biome_type();
    new_biome_type->id = P::HashId("NEW1"); // For custom biomes, use HashId to prevent conflicts with other mods
    new_biome_type->color = {.x = 1.0, .y = 1.0, .z = 0.5}; // Background color, float RGB
    new_biome_type->light = 1.0f; // Ambient light brightness
    // new_biome_type->flags = 1; // Safe zone
    new_biome_type->bumpyness = 5.0f; // Fine wall bumpiness
    new_biome_type->ambient_music_id = SONG_INDEX;
    new_biome_type->battle_music_id = 2;
    new_biome_type->tracked = 1;

    // Terrain generation
    // Play around with the Property Editor mod to see what these do!
    new_biome_type->noise_amount = 0.15f; // Random dithering
    new_biome_type->fbm_amount = 0.10f; // Fractal noise amount
    new_biome_type->fbm_base_frequency = 0.1f; // 1 / noise scale
    new_biome_type->fbm_octaves = 4.0f; // Number of fractal layers
    new_biome_type->fbm_gain = 0.5f; // Influence multiplier for each subsequent fmb octave
    new_biome_type->neighbor_fbm = 0.0f; // How much should terrain cells consider their neighbors
    new_biome_type->neighbor_amount = 0.0f; // Bias towards filled terrain cells also having filled neighbors
    new_biome_type->base_amount = 0.02f; // Base emptiness amount

    // Cell spawning
    new_biome_type->cell_chance = 0.5f;
    new_biome_type->cell_max_neighbors = 1;
    //new_biome_type->pool; // TODO: Figure out how cell pools work

    // Add more biomes by copying the code above and changing the id:
    // new_biome_type = P::new_biome_type();
    // new_biome_type->id = P::str_to_id("NEW2");
    // ...

    // We can also edit existing biome types
    // Lets make dark zone bright
    P::biome_type* dark_zone_biome_type = &P::w->biome_types[P::get_biome_index(P::str_to_id("DARK"))];
    dark_zone_biome_type->light = 1.0f;

    // Add creatures like this:
    P::add_creature_spawn_chance(P::get_biome_index(new_biome_type->id), P::str_to_id("DUMY"), 0.1f, 1, 1.0f);
}

struct biome {
    // Vanilla biomes have 1 core each so this doesnt really need to be a vector
    // I might lay this out better in the future
    std::vector<P::biome_core*> cores;
    std::vector<P::biome_node*> nodes;
};
static std::unordered_map<uint, biome> vanilla_biomes;

void AddExampleBiome() {
    auto new_core = P::create_biome_core(P::HashId("NEW1"), /* target size = */1000);
    // We need to add at least 1 biome node and edge to make out biome a part of the map
    // Edges are spring constraints that determine the shape of the map
    auto* other_node = vanilla_biomes[P::str_to_id("ICEE")].nodes[0]; // The 0th node of the ice biome
    auto* new_node = P::add_biome_node(new_core); // New node for our biome
    P::biome_edge new_edge{
        .node = nullptr, .next = nullptr,
        .dir = {.x = 1, .y = 0},
        .spacing = 200, // Edges with a short spacing will keep biomes close together, while edges with a long spacing will keep them far apart
        .randomness = 0.2,
        .stiffness = 0.05f, // The spacing of edges with a high stiffness will be prioritised over edges with low stiffness
        .bias = 0,
        .virtual_edge = 0
    };
    P::add_biome_edge(other_node, new_node, new_edge.dir, &new_edge);

    // We also need to add an entrance so that our biome can be entered
    P::biome_entrance entrance{
        .core_a=0, .core_b=0, .n_entrances=1, .boss_id=0, .boss_xp=0, .boss_params={.body_id=0, .orientation={.x=0, .y=0}},
        .achievement_index=0, .not_boss=1, .direct=1, .optional=0, .room_exit=0
    };
    auto* other_core = vanilla_biomes[P::str_to_id("ICEE")].cores[0];
    P::add_biome_entrance(new_core, other_core, &entrance);

    // You can also merge biomes, which removes the walls separating them like with STRT and TOXC
    P::merge_biomes(new_core, other_core);

    // We can also modify existing biome cores, nodes, edges, entrances, etc
    // Currently its a pain to find the thing that you want to edit, I will make a tool to make that easier later
}

void OnAdjustBiomeNodes(float param_1) {
    if (vanilla_biomes.empty()) {
        // Collect the vanilla biome nodes and cores by id to make them easy to refer to
        for (auto i = 0; i < P::w->map.n_biome_nodes; i++) {
            auto* node = &P::w->map.biome_nodes[i];
            uint type = P::w->biome_types[P::w->map.cores[node->core_index].biome_index].id;
            vanilla_biomes[type].nodes.push_back(node);
        }
        for (auto i = 0; i < P::w->map.n_cores; i++) {
            auto* core = &P::w->map.cores[i];
            uint type = P::w->biome_types[core->biome_index].id;
            vanilla_biomes[type].cores.push_back(core);
        }

        // Add your biomes
        AddExampleBiome();
    }
    P::Next<void>(param_1);
}

void P::InitialiseMod() {
    P::Hook<"init_biome_types">(OnInitBiomeTypes);
    P::Hook<"load_sounds">(OnLoadSounds);
    P::Hook<"adjust_biome_nodes">(OnAdjustBiomeNodes);
}
