#pragma once

#include "ecs/system-manager.hpp"
#include "ecs/component-manager.hpp"
#include "ecs/entity-manager.hpp"

#include <memory>

namespace ecs{

template<unsigned int MAX_COMPONENTS>
class ECS{
    public:
    ECS(){}

    Entity add_entity(){
        return this->entity_manager->create_entity();
    }

    Entity add_entity(){
        Entity e = this->entity_manager->create_entity();

        return e;
    }

    template<typename T>
    void add_component_type(){
        this->component_manager->register_component<T>();
    }

    template<typename T>

    private:

    std::unique_ptr<EntityManager<MAX_COMPONENTS>> entity_manager = std::make_unique<EntityManager<MAX_COMPONENTS>>();
    std::unique_ptr<ComponentManager<MAX_COMPONENTS>> component_manager = std::make_unique<ComponentManager<MAX_COMPONENTS>>();
    std::unique_ptr<SystemManager> system_manager = std::make_unique<SystemManager>();
};

}