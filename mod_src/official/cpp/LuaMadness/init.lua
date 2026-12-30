local M = { api_version = 8 }
local MOD_NAME, MOD_FILEPATH = ...

local ffi = require("ffi")

ffi.cdef[[
typedef unsigned int uint;

typedef struct
{
    union
    {
        struct
        {
            int x;
            int y;
        };
        int data[2];
    };
} int_2;

typedef struct
{
    union
    {
        struct
        {
            float x;
            float y;
        };
        float data[2];
    };
} real_2;

typedef struct
{
    union
    {
        struct
        {
            float x;
            float y;
            float z;
        };
        float data[3];
    };
} real_3;

typedef struct
{
    union
    {
        struct
        {
            float x;
            float y;
            float z;
            float w;
        };
        float data[4];
    };
} real_4;

typedef struct
{
    union
    {
        int id;
        int id_packed[16];
    };
    union
    {
        int body_id;
        int body_id_packed[16];
    };
    union
    {
        int bone_id;
        int bone_id_packed[16];
    };
    union
    {
        int material_index;
        int material_index_packed[16];
    };
    union
    {
        float voltage;
        float voltage_packed[16];
    };
    union
    {
        float voltage_dot;
        float voltage_dot_packed[16];
    };
    union
    {
        float peak_voltage;
        float peak_voltage_packed[16];
    };
    float directional_voltage[96];
    float directional_eq_voltage[96];
    float directional_conductance[96];
    union
    {
        float shock;
        float shock_packed[16];
    };
    union
    {
        float temperature;
        float temperature_packed[16];
    };
    union
    {
        float frozen_multiplier;
        float frozen_multiplier_packed[16];
    };
    union
    {
        float maturity;
        float maturity_packed[16];
    };
    union
    {
        float health;
        float health_packed[16];
    };
    union
    {
        float damage;
        float damage_packed[16];
    };
    union
    {
        float bloodless_damage;
        float bloodless_damage_packed[16];
    };
    union
    {
        float screenshakeless_damage;
        float screenshakeless_damage_packed[16];
    };
    union
    {
        float burn_damage;
        float burn_damage_packed[16];
    };
    union
    {
        float ice_damage;
        float ice_damage_packed[16];
    };
    union
    {
        float healing;
        float healing_packed[16];
    };
    union
    {
        float dealt;
        float dealt_packed[16];
    };
    union
    {
        float explosive_damage_multiplier;
        float explosive_damage_multiplier_packed[16];
    };
    union
    {
        float heat_damage_multiplier;
        float heat_damage_multiplier_packed[16];
    };
    union
    {
        float poison;
        float poison_packed[16];
    };
    union
    {
        float mutagen;
        float mutagen_packed[16];
    };
    union
    {
        int mutagen_material_index;
        int mutagen_material_index_packed[16];
    };
    union
    {
        float leeching;
        float leeching_packed[16];
    };
    union
    {
        float value;
        float value_packed[16];
    };
    union
    {
        float value2;
        float value2_packed[16];
    };
    union
    {
        int n_colors;
        int n_colors_packed[16];
    };
    union
    {
        float mass;
        float mass_packed[16];
    };
    union
    {
        float x;
        float x_packed[16];
    };
    union
    {
        float y;
        float y_packed[16];
    };
    union
    {
        float x_dot;
        float x_dot_packed[16];
    };
    union
    {
        float y_dot;
        float y_dot_packed[16];
    };
    union
    {
        float rot_x;
        float rot_x_packed[16];
    };
    union
    {
        float rot_y;
        float rot_y_packed[16];
    };
    union
    {
        float curl_x;
        float curl_x_packed[16];
    };
    union
    {
        float curl_y;
        float curl_y_packed[16];
    };
    union
    {
        float r;
        float r_packed[16];
    };
    union
    {
        float base_r;
        float base_r_packed[16];
    };
    union
    {
        float range_multiplier;
        float range_multiplier_packed[16];
    };
    float spacing[96];
    union
    {
        float target_spacing;
        float target_spacing_packed[16];
    };
    union
    {
        uint flags;
        uint flags_packed[16];
        struct
        {
            uint open_sides : 6;
            uint touched : 1;
            uint health_gated : 1;
            uint kill : 1;
            uint floodfill_needed : 1;
            uint linking : 1;
            uint link_attracting : 1;
            uint self_touching : 1;
            uint poison_immune : 2;
            uint nontrivial_bone : 1;
            uint temp_rigid : 1;
            uint cell_collision : 1;
            uint no_explosive_regen_delay : 1;
            uint has_brain_fn : 1;
            uint recolored : 1;
            uint sync_health : 1;
            uint custom_mass : 1;
            uint was_in_medium : 1;
            uint removed : 1;
            uint sliced : 1;
        };
    };
    union
    {
        float light_radius;
        float light_radius_packed[16];
    };
    union
    {
        int n_contacts;
        int n_contacts_packed[16];
    };
    union
    {
        float stickyness;
        float stickyness_packed[16];
    };
    union
    {
        float stickyness_timer;
        float stickyness_timer_packed[16];
    };
    union
    {
        float wall_force;
        float wall_force_packed[16];
    };
    union
    {
        int attached;
        int attached_packed[16];
    };
    union
    {
        int linked;
        int linked_packed[16];
    };
    union
    {
        int target_body_id;
        int target_body_id_packed[16];
    };
    union
    {
        float phasing;
        float phasing_packed[16];
    };
    union
    {
        float drag_reduction;
        float drag_reduction_packed[16];
    };
    union
    {
        float detected_light;
        float detected_light_packed[16];
    };
    union
    {
        float map_light;
        float map_light_packed[16];
    };
    union
    {
        float voltage_multiplier;
        float voltage_multiplier_packed[16];
    };
    union
    {
        float rigidity;
        float rigidity_packed[16];
    };
    union
    {
        float stasis;
        float stasis_packed[16];
    };
    union
    {
        int floodfilled;
        int floodfilled_packed[16];
    };
    union
    {
        float old_voltage;
        float old_voltage_packed[16];
    };
    union
    {
        float old_temperature;
        float old_temperature_packed[16];
    };
    union
    {
        float old_health;
        float old_health_packed[16];
    };
    union
    {
        float equilibrium_voltage;
        float equilibrium_voltage_packed[16];
    };
    union
    {
        float total_conductance;
        float total_conductance_packed[16];
    };
    union
    {
        float equilibrium_temperature;
        float equilibrium_temperature_packed[16];
    };
    union
    {
        float total_heat_conductance;
        float total_heat_conductance_packed[16];
    };
    union
    {
        float wall_temperature;
        float wall_temperature_packed[16];
    };
    //cell_extra extra_fields[16];
    char other_stuff[3072];
} cell;

typedef struct
{
    uint id;
    const char* name;
    int next_variant;
    uint tags;
    uint tier;
    float drop_weight;
    int spawn_with[4];
    float base_cost;
    float random_cost;
    float genome_size;
    float growth_rate;
    float max_health;
    float transfer_rate;
    float regen;
    float regen_delay_multiplier;
    union
    {
        struct
        {
            uint attach_to_cells : 1;
            uint attach_to_walls : 1;
            uint poison_immune : 2;
            uint no_electric_growth : 1;
            uint penetrate_walls : 1;
            uint self_touching : 1;
            uint is_cancer : 1;
            uint is_directional : 1;
            uint show_adjacency : 1;
            uint show_direction : 1;
            uint show_neighbor_direction : 1;
            uint is_hard : 1;
            uint play_note : 1;
            uint no_recolor : 1;
            uint sync_health : 1;
            uint is_stem : 1;
        };
        uint flags;
    };
    float density;
    float sharpness;
    float leeching;
    float hardness;
    float max_radial_force;
    float max_angular_force;
    float base_radius;
    float radial_compliance;
    float angular_compliance;
    float plasticity;
    float friction;
    float restitution;
    float drag;
    float tangent_drag;
    float movement_force;
    float conductivity;
    float leak_conductivity;
    float capacitance;
    float inv_capacitance;
    float directional_conductivity;
    float heat_conductivity;
    float leak_heat_conductivity;
    float heat_capacity;
    float inv_heat_capacity;
    real_4 base_color;
    float light_radius;
    float light_intensity;
    real_3 emission;
    int texture_type;
    real_2 uv;
    int combine_material_index1;
    int combine_material_index2;
    void (*physics_update_fn)(cell *);
    void (*force_update_fn)(cell *);
    void (*electric_update_fn)(cell *);
    void (*connection_update_fn)(cell *);
    void (*collision_fn)(cell *, cell *, int);
    void (*brain_fn)(cell *);
    void (*destroyed_fn)(cell *);
} material_t;

typedef struct body body;

typedef struct
{
    real_2 movement;
    float rotation;
    float movement_weight;
    float rotation_weight;
    real_2 grab_target;
    float grab_weight;
    float grab_dir;
    bool abilities[3];
    void (*fun)(body *);
    real_2 old_movement;
    float old_rotation;
    real_2 old_grab_target;
    float old_grab_weight;
    float old_grab_dir;
    bool old_abilities[3];
    int target;
    int old_target;
    int action;
    real_2 target_point;
    double values[32];
} brain_t;

typedef struct body
{
    int id;
    int creature_index;
    char plan[52]; // use normal lua to read plan
    int* cell_map;
    cell* first_cell;
    cell* last_cell;
    int parent_id;
    int holder_id;
    float team;
    float original_team;
    float charm_duration;
    void* boss_part;
    float cost_limit;
    float max_health;
    float total_cost;
    float age;
    int xp;
    int next_levelup;
    int last_levelup;
    int level;
    float xp_timer;
    float xp_alpha;
    float cost_discount;
    float bonus_health_multiplier;
    float abstract_acceleration;
    uint loaded : 1;
    uint floodfill_needed : 1;
    uint rooted : 1;
    uint touched : 1;
    uint sliced : 1;
    uint is_boss : 1;
    uint show_damage_numbers : 1;
    uint snap : 1;
    uint pickupable : 1;
    uint activated : 1;
    uint is_safe : 1;
    uint kill : 1;
    uint kill_slowly : 2;
    uint unload : 1;
    uint plan_modified : 1;
    uint cell_collision : 1;
    uint no_regen_delay : 1;
    uint regen_boost;
    float avg_phasing;
    real_2 spawn_x;
    int n_cells;
    real_2 center_of_mass;
    real_2 old_center_of_mass;
    real_2 center_of_mass_dot;
    real_2 old_center_of_mass_dot;
    float radius;
    float mass;
    float invmass;
    float cell_cost;
    float max_grown;
    float health;
    float damage;
    float damage_timer;
    float poison_damage;
    float burn_damage;
    float healing;
    float global_healing;
    real_2 cost_centroid;
    real_2 orientation;
    real_2 old_orientation;
    float omega;
    real_2 global_body_force;
    float wall_force;
    float old_wall_force;
    float avg_shock;
    float avg_temperature;
    float vision_radius;
    float text_alpha;
    float damage_number;
    float damage_number_timer;
    union
    {
        struct
        {
            uint portal_index : 8;
            uint in_portal : 1;
        };
        uint portal_info;
    };
    float portal_timer;
    brain_t brain;
    char other_stuff[64];
} body;
]]

function game_function(addr, signature)
    return ffi.cast(signature, addr)
end

function resolve(name, signature)
    return game_function(resolve_symbol(name), signature)
end

str_to_id = resolve("str_to_id", "unsigned int (*)(const char*)")
get_material_index = resolve("get_material_index", "int (*)(unsigned int)")
materials_list = resolve("materials_list", "material_t*")
n_materials = resolve("n_materials", "int")
get_living_body = resolve("get_living_body", "body* (*)(int param_1)")
get_cell_by_id = resolve("get_cell_by_id", "cell* (*)(int param_1)")

return M