#pragma once
#include "generated/game_functions/essential.h"
#include "generated/game_functions/math.h"

namespace P {
    inline int GetMutationCount(body* body, const int mutation_index) {
        // Might move getting aux data to its own helper
        return *(body_auxiliary_data_from_body(body) + mutation_index);
    }

    inline int GetMutationCount(const int body_id, const int mutation_index) {
        // Might move getting aux data to its own helper
        return *(body_auxiliary_data_from_id(body_id) + mutation_index);
    }

    inline void CreateMutationPickup(const P::mutation_pickup& pickup)
    {
        if (P::w->max_mutation_pickups <= P::w->n_mutation_pickups)
        {
            P::w->max_mutation_pickups *= 2;
            if (!P::expand_memory(&P::w->mutation_pickups_memory, P::w->max_mutation_pickups * sizeof(P::mutation_pickup)))
            {
                return;
            }
        }
        P::w->mutation_pickups[P::w->n_mutation_pickups++] = pickup;
    }
}
