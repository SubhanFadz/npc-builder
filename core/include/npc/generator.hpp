#pragma once
#include "types.hpp"
#include "appearance.hpp"
#include "conditions.hpp"
#include "profile.hpp"
#include "pixel_buffer.hpp"
#include "rng.hpp"

namespace npc {

// Runtime equipment slots; an empty loadout preserves the original renderer.
struct EquipmentLoadout {
    // 0 = none, 1..6 = procedural item designs.
    uint8_t shirt{0};
    uint8_t pants{0};
    uint8_t armor{0};
    uint8_t boots{0};
};

namespace detail {
    // Internal rendering implementation hook (accessible for generator and testing detail)
    PixelBuffer render_internal(
        const HumanAppearance& appearance,
        const PhysicalConditionSet& conditions,
        const AnimationCommand& cmd,
        const BodyGeometry* override_geo,
        const EquipmentLoadout* equipment = nullptr,
        PixelBuffer* equipment_sprite = nullptr
    );
}

class CharacterGenerator {
public:
    static constexpr int CANVAS_WIDTH = 32;
    static constexpr int CANVAS_HEIGHT = 48;

    // Generate random appearance deterministically from seed (legacy)
    static HumanAppearance generate_from_seed(uint64_t seed, uint32_t npc_id = 1);

    // Generate canonical CharacterProfile deterministically from seed
    static CharacterProfile generate_profile_from_seed(uint64_t seed, uint32_t npc_id = 1) {
        auto app = generate_from_seed(seed, npc_id);
        app.generator_version = HairModules::version;
        // Independent stream leaves body, palette and facial proportions stable.
        DeterministicRNG rng(seed ^ 0x48414952ULL);
        HairModules modules{};
        modules.cut = rng.range_int(0, 7);
        modules.fringe = modules.cut ? rng.range_int(0, 3) : 0;
        modules.beard = rng.range_int(0, 3) == 0 ? rng.range_int(1, 2) : 0;
        app.face.hair_style = modules.pack();
        return CharacterProfile::from_legacy(app);
    }

    // Render character using canonical CharacterProfile and AnimationCommand
    static PixelBuffer render_profile(
        const CharacterProfile& profile,
        const AnimationCommand& cmd
    ) {
        auto app = profile.to_legacy_appearance();
        auto geo = profile.derived_geometry();
        return detail::render_internal(app, profile.physical.conditions, cmd, &geo);
    }

    static PixelBuffer render_equipped(const CharacterProfile& profile,
                                       const AnimationCommand& cmd,
                                       const EquipmentLoadout& equipment) {
        auto app = profile.to_legacy_appearance();
        auto geo = profile.derived_geometry();
        return detail::render_internal(app, profile.physical.conditions, cmd, &geo, &equipment);
    }

    // Generate isolated transparent equipment sprites in character canvas coordinates.
    static PixelBuffer render_equipment_sprite(const CharacterProfile& profile,
                                               const AnimationCommand& cmd,
                                               const EquipmentLoadout& equipment) {
        auto app = profile.to_legacy_appearance();
        auto geo = profile.derived_geometry();
        PixelBuffer sprite;
        detail::render_internal(app, profile.physical.conditions, cmd, &geo, &equipment, &sprite);
        return sprite;
    }

    // Render character to pixel buffer based on appearance, conditions, and animation command (legacy public API)
    static PixelBuffer render(
        const HumanAppearance& appearance,
        const PhysicalConditionSet& conditions,
        const AnimationCommand& cmd
    ) {
        return detail::render_internal(appearance, conditions, cmd, nullptr);
    }
};

} // namespace npc
