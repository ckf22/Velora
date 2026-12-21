#pragma once

#include "ecs/system-manager.hpp"
#include "ecs/component-manager.hpp"
#include "ecs/entity-manager.hpp"

#include <memory>
#include <type_traits>

namespace ecs{

template<unsigned int MAX_COMPONENTS>
class ECS{
    using Signature = std::bitset<MAX_COMPONENTS>;
    public:

    ECS(){}

    template<mytype T>
    void register_component(){
        this->component_manager-> template register_component<T>();
    }

    template<mytype ... Ts>
    void register_components(){
        ([&]{
            this->register_component<Ts>();
        } (), ...);
    }

    [[nodiscard]] inline Entity create_entity() noexcept {
        return this->entity_manager->create_entity();
    }

    [[nodiscard]] inline Entity create_entity(const Signature s) noexcept {
        Entity e = this->entity_manager->create_entity();

        this->update_components(e, s);

        return e;
    }

    template<mytype ... Ts>
    [[nodiscard]] inline Entity create_entity(Ts& ... values) noexcept {
        Entity e = this->entity_manager->create_entity();

        (   this->add_component_to_entity< std::decay_t<Ts> >  ( std::forward<Ts>(values) ),    ...);

        return e;
    }

    inline void destroy_entity(Entity e) noexcept {
        this->entity_manager->destroy_entity(e);
        this->component_manager->destroy_entity(e);
    }

    inline void update_components(const Entity e, const Signature s) noexcept {
        Signature& old = this->entity_manager->get_signature(e);

        for(unsigned int i = 0; i < this->component_manager->get_component_count(); ++i){
            // register new component
            if( old[i] == false && s[i] == true ){
                this->component_manager->add_component_to_entity(e, i);
            }
            if( old[i] == true && s[i] == false ){
                this->component_manager->remove_component(e, i);
            }
        }

        // Initialising the signature stored in the EntityManager using the write ref
        old = s;
    }

    template<mytype T>
    inline void add_component_to_entity(const Entity e, T value){
        auto& s = this->entity_manager->get_signature(e);
        
        auto index = this->component_manager-> template get_type_index<T>();

        assert( s[index] == false && "Component must not be registered twice" );

        s[index] = true;

        this->component_manager-> template add_component_to_entity<T>(e, value);
    }

    template<mytype T>
    inline void remove_component_from_entity(const Entity e){
        auto& s = this->entity_manager->get_signature(e);
        
        auto index = this->component_manager-> template get_type_index<T>();

        assert( s[index] == true && "Component must have been registered with Entity to be removed" );

        s[index] = false;

        this->component_manager-> template remove_component<T>(e);
    }


    template<mytype T>
    [[nodiscard]] inline T& get_component(const Entity e) noexcept {
        return this->component_manager-> template get_component<T>(e);
    }


    template<mytype T>
    inline void set_component(const Entity e, T&& value){
        this->component_manager->template set_component<T>(e, value);
    }

    template<mytype T>
    inline void set_component(const Entity e, T value){
        this->component_manager->template set_component<T>(e, value);
    }

    void print(){
        std::cout << "ECS, " << MAX_COMPONENTS << " Max Components\n\nEntity Manager:\n";

        this->entity_manager->print();

        std::cout << std::endl << "\nComponent Manager\n";

        this->component_manager->print();

        std::cout << std::endl;
    }

    private:

    std::unique_ptr<EntityManager<MAX_COMPONENTS>> entity_manager  { std::make_unique<EntityManager<MAX_COMPONENTS>>() };
    std::unique_ptr<ComponentManager<MAX_COMPONENTS>> component_manager  { std::make_unique<ComponentManager<MAX_COMPONENTS>>() };
    std::unique_ptr<SystemManager> system_manager  { std::make_unique<SystemManager>() };
};

}