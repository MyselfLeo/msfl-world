//
// Component.hpp
//

#pragma once

#include <format>
#include <memory>
#include <string>
#include <unordered_map>

#include <wrld/concepts.hpp>

namespace wrld {
    class Resource;
    class World;
    typedef size_t EntityID;

    template<ResourceConcept>
    class Rc;

    /// Components can be attached to an Entity to customize its behaviour.
    class Component : public std::enable_shared_from_this<Component> {
    public:
        virtual ~Component() = default;

        Component(EntityID entity_id, World &world);

        [[nodiscard]] EntityID get_entity() const;

        // /// Return a pointer to the component of the given type
        // /// attached to the same object as this component.
        // /// Throws std::runtime_error if no component of this type
        // /// is attached to the object.
        // template<ComponentConcept C>
        // std::shared_ptr<C> get_component();
        //
        // /// Return an optional pointer to the component of the given type
        // /// attached to the same object as this component.
        // template<ComponentConcept C>
        // std::optional<std::shared_ptr<C> > get_component_opt();

        static std::string get_type() { return "Component"; }

        // todo: move to a higher class common with component
        // virtual void load_default_resources() = 0;

    protected:
        EntityID entity_id;
        World &world;

        template<ResourceConcept R>
        void attach_resource(const std::string &unique_name, const Rc<R> &resource);

        template<ResourceConcept R>
        Rc<R> get_resource(const std::string &unique_name) const;

        void detach_resource(const std::string &unique_name);

        bool has_resource(const std::string &unique_name) const;

        std::unordered_map<std::string, Rc<Resource> > attached_resources;
    };
} // namespace wrld

#include <wrld/components/Component.tpp>
