#pragma once
#include "plasmid_api.h"
#include "generated/game_functions/creatures.h"
#include "generated/game_functions/mutations.h"

// See Primordialis/data/scripts/creature_funcs.h for all the vanilla C++ brains to use as examples!

// Let's code a brain for our fish!
// Green fish (modeled after the green fish in the old official art) attack pattern is this:
// - Always avoid walls and allies
// - If it doesn't see any enemies, swim around idly
// - If it's damaged, flee, boosting with Ability 3
// - If it's healthy, attack:
//     1. Charge at the target using Ability 2 to spit the acid at the enemy
//     2. When it gets close, spin around, spraying poison with Ability 1

// Now let's translate this to code!
inline void GreenFishBrain(P::body *self) {

    // First, look around for enemies
    // aggro looks for enemies around a creature in a given range, and returns a valid target if it finds one
    // sets brain.target_point to the target location if visible
    // sets the action to search if its within line of sight, or chase otherwise
    self->vision_radius = 800.0;
    P::body* target = P::aggro(self, self->radius);

    // Now lets code the basic state logic:
    const float health_percent = 100.0f * self->health / self->max_health;
    if (not target) {
        // No target
        self->brain.action = ACT_IDLE;
    }
    else if (health_percent < 50.0f) {
        // HP under 50%
        self->brain.action = ACT_RUN;
    }
    else {
        // HP over 50%
        // Do nothing special here
        // Attack logic is below
    }

    // Now lets implement the behaviours.
    // You could just as well implement them in the ifs and elses above,
    // but in this example I will implement them below to show the step-by-step thinking process,
    // and because I think this way is more organised

    // Label what the ability triggers do using references
    bool* spray_poison = &self->brain.abilities[0]; // Use ability 1
    bool* spit_acid = &self->brain.abilities[1]; // Use ability 2
    bool* boost = &self->brain.abilities[2]; // Use ability 3

    // Helpful values that we will need later
    P::real_2 delta = self->brain.target_point-self->cost_centroid;
    P::real_2 dir = P::normalize_or_zero(delta);
    float rel_motion_towards_target = P::dot(self->orientation, dir);
    float rel_rotation_towards_target = P::cross(self->orientation, dir);

    // Default avoidance
    P::avoid_walls(self, 100.0f); // Avoid range is 100 to be safe
    P::avoid_allies(self, 100.0f); // Avoid allies to be polite

    // A switch statement is like a chain of if else statements
    // that compare the same value to different cases
    switch (self->brain.action) {
    default: // Default is idle
    case ACT_IDLE: {
        P::passive_ai(self, 200.0f);
    } break;
    case ACT_RUN: {
        P::avoid_body(self, target, 500.0f);
        *boost = true;
    } break;
    case ACT_SEARCH: {
        P::passive_ai(self, self->radius);
        // *spit_acid = true;
    } break;
    case ACT_CHASE: {
        // Move towards the target
        // self->brain.rotation = rel_rotation_towards_target;
        // self->brain.movement.x = rel_motion_towards_target;

        // Move forward and turn to face the target
        self->brain.rotation = -atan2(rel_rotation_towards_target, rel_motion_towards_target);
        self->brain.movement.x = std::max(0.0f, rel_motion_towards_target);

        if (norm(delta) < 100.0) {
            self->brain.action = ACT_ATTACK;
        }
        if (rel_motion_towards_target > 0.5f) { // facing towards target
            *boost = true;
            *spit_acid = true;
        }
    } break;
    case ACT_ATTACK: {
        // Move away from the target
        // self->brain.rotation = -rel_rotation_towards_target; // Rotate away
        // self->brain.movement.x = -rel_motion_towards_target; // Move away

        // Move forward and turn to face away from the target
        self->brain.rotation = atan2(rel_rotation_towards_target, rel_motion_towards_target);
        self->brain.movement.x = std::max(0.0f, -rel_motion_towards_target);

        if (norm(delta) > 300.0f) {
            self->brain.action = ACT_CHASE;
        }
        *boost = true;
        if (rel_motion_towards_target < -0.5f) { // facing away from target
            *spray_poison = true;
        }
    } break;
    }
}

inline void GreenFishSpawn(P::body* self, P::real_2 pos) {
    // Lets give our fish the toxic blood mutation
    auto toxic_blood_id = P::id_t{.string="TOXIC_BLOOD"};
    P::give_mutation(self, P::get_mutation_index(&toxic_blood_id), nullptr, 0);

    // Lets also give our fish mutagenic poison imbued with a combo of hesitant neuron and speedometer
    // Which will reduce the creature's speed to 1
    int imbues[] = {P::MatRef{"WAIT"}, P::MatRef{"SPED"}};
    P::give_mutation(self, P::mut_mutagenic_poison_index, imbues, 2); // The final param is the number of imbues
}

inline void GreenFishDeath(P::body* self) {
    // Spawn a single mutagenic poison mutation pickup on death
    P::CreateMutationPickup(P::mutation_pickup{
        .nodes = {P::pickup_node{.mutation_index = P::mut_mutagenic_poison_index}},
        .n_nodes = 1, .x = self->center_of_mass, .x_dot = self->center_of_mass_dot,
    });
}

inline void AddGreenFish() {
    P::creature_t creature{};
    creature.id = P::HashId("Green Fish");
    creature.ai_func = GreenFishBrain;      // ai_func runs every tick
    creature.spawn_func = GreenFishSpawn;   // spawn_func runs when the creature is spawned
    creature.death_func = GreenFishDeath;   // death_func runs when the creature is died
    static auto filename = (P::mod_path/"green_fish.bod").string(); // Get path to our bod and convert
    creature.filename = filename.c_str();
    P::load_body_plan(&creature.plan, creature.filename); // Load the body plan
    P::creature_list[P::n_creatures++] = creature; // Save the creature to the end of the creature list
}