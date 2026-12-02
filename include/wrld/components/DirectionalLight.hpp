//
// Created by leo on 8/23/25.
//

#pragma once

#include <wrld/components/Component.hpp>
#include <wrld/components/Transform.hpp>
#include <glm/vec3.hpp>

namespace wrld::cpt {

    /// A DirectionalLight provides lighting at a specific angle,
    /// as if it was infinitely far from the scene
    class DirectionalLight final : public Component {
    public:
        using required_components = std::tuple<Transform>;

        DirectionalLight(EntityID entity_id, World &world, const glm::vec3 &color, float intensity);

        [[nodiscard]] glm::vec3 get_color() const;
        void set_color(const glm::vec3 &color);

        [[nodiscard]] float get_intensity() const;
        void set_intensity(float intensity);

        static std::string get_type() { return "DirectionalLight"; }

    private:
        glm::vec3 color;
        float intensity;

    public:
    };

} // namespace wrld::cpt
