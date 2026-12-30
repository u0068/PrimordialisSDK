-- api_version should be the current version of the modloader, if your mod requires a more recent version than is installed we will error
local M = { api_version = 8 }
local MOD_NAME, MOD_FILEPATH = ...

_G[MOD_NAME..".spawn_function"] = function(body_id, x, y)

	game_print("ye")

	body_ptr = get_living_body(body_id)
	body_ptr.pickupable = 1 -- directly edit the body table

    return {}
end

function M.post(api, config)
	local old_creature_list = creature_list
	creature_list = function(...)

		local r = { old_creature_list(...) }

		register_creature(
			"TEST",
			"body plans/grub.bod",
			nil,
			MOD_NAME..".spawn_function"
		)
		return unpack(r)
	end

	local old_init_biomes = init_biomes
	init_biomes = function(...)
		local r = { old_init_biomes(...) }
		add_creature_spawn_chance("STRT", "TEST", 1, 1)
		return unpack(r)
	end
end

return M
