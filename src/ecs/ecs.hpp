#pragma once

#include <vector>
#include <memory>

#include "ecs/entity-manager.hpp"
#include "ecs/component-manager.hpp"
#include "ecs/system-manager.hpp"
#include "ecs/types.hpp"

namespace ecs{


template<std::size_t MaxComponents>
class ECS{
    using Signature = std::bitset<MaxComponents>;
    public:

    ECS(){}


    template<component_typename ... Ts>
    [[nodiscard]] std::vector<ComponentID> register_components(){
        std::vector<ComponentID> result{sizeof...(Ts), 0};
        
    }


    template<component_typename ... Ts>
    [[nodiscard]] Entity add_entity(Ts ... values){}

    template<component_typename ... Ts>
    [[nodiscard]] Entity add_entity(Ts&& ... values){}

    // Slower than typed function
    [[nodiscard]] Entity add_entity(Signature signature);


    template<component_typename ... Ts>
    void change_components(const Entity entity, Ts ... values){}

    template<component_typename ... Ts>
    void change_components(const Entity entity, Ts&& ... values){}

    void update_signature(const Entity entity, const Signature signature){}


    template<component_typename ... Ts>
    void set_components(const Entity entity, Ts ... values){}

    template<component_typename ... Ts>
    void set_components(const Entity entity, Ts&& ... values){}


    template<component_typename T>
    [[nodiscard]] T& get_component(const Entity entity){}


    void destroy_entity(const Entity entity){}



    template<component_typename ... Ts>
    SystemID add_system(){}

    SystemID add_system(std::vector<Entity> entities){}



    private:

    template<component_typename T>
    [[nodiscard]] inline ComponentID internal_register_component(){}


    SystemManager systems{};

    ComponentManager<MaxComponents> components{};
    
    EntityManager<MaxComponents> entities{100};
};

}