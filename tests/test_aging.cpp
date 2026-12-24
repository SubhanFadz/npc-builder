#include "npc/generator.hpp"
#include "npc/serializer.hpp"
#include "test_framework.hpp"
int main() {
    auto p = npc::CharacterGenerator::generate_profile_from_seed(12345);
    npc::AnimationCommand cmd{};
    auto adult = npc::CharacterGenerator::render_profile(p, cmd);
    npc::EquipmentLoadout loadout{1, 1, 1, 1};
    for (int age : {1, 4, 5, 12, 13, 17, 18, 40, 60, 80, 100}) {
        p.age_years = age;
        npc::CharacterProfile restored;
        TEST_ASSERT(npc::Serializer::deserialize_profile(npc::Serializer::serialize_profile(p), restored));
        TEST_ASSERT(restored == p);
        auto image = npc::CharacterGenerator::render_profile(p, cmd);
        TEST_ASSERT(image.pixels == npc::CharacterGenerator::render_profile(restored, cmd).pixels);
        if (age < 18 || age >= 60) TEST_ASSERT(image.pixels != adult.pixels);
        auto base = image;
        for (auto slot : {npc::EquipmentLoadout{1,0,0,0}, npc::EquipmentLoadout{0,1,0,0}, npc::EquipmentLoadout{0,0,1,0}, npc::EquipmentLoadout{0,0,0,1}}) {
            auto overlay = npc::CharacterGenerator::render_equipment_sprite(p, cmd, slot);
            for (int y = 0; y < overlay.height; ++y)
                for (int x = 0; x < overlay.width; ++x)
                    base.set_pixel(x,y,overlay.get_pixel(x,y));
        }
        TEST_ASSERT(base.pixels == npc::CharacterGenerator::render_equipped(p, cmd, loadout).pixels);
    }
    p.age_years = 0;
    TEST_ASSERT(!npc::ProfileValidator::validate(p).is_ok());
    p.age_years = 101;
    TEST_ASSERT(!npc::ProfileValidator::validate(p).is_ok());
    return npc::test::failure_count() ? 1 : 0;
}
