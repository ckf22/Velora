#pragma once

#include "ecs/component-array.hpp"

#include <memory>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>
#include <bitset>

namespace ecs{

template<std::size_t MAX_COMPONENTS>
class ComponentManager{
    using Signature = std::bitset<MAX_COMPONENTS>;
    struct TypeData{
        std::string name;
        Component component_id{};
        // Required for void ptr access
        std::size_t byte_size;
        std::size_t index;

        inline void print() const noexcept {
            std::cout << "{name:'" << this->name << "',component_id:" << this->component_id << ",size(bytes):" << this->byte_size << ",index:" << this->index << "}"; 
        }
    };
  public:
    ComponentManager(){}

    ~ComponentManager(){}

    template<typename T>
    void register_component(){
        assert( this->name_map.find(typeid(T).name()) == this->name_map.end() && "Type must not be registered more than once" );
        assert( this->array_count < MAX_COMPONENTS );

        TypeData info{
            .name = typeid(T).name(),
            .component_id = this->id_gen.generate(),
            .byte_size = sizeof(T),
            .index = this->array_count
        };

        std::cout << "Component Type registered: " << info.name << std::endl;

        this->name_map.insert({ info.name, info });
        this->component_id_map.insert({ info.component_id, info });

        this->arrays[info.index] = std::move( std::make_shared<ComponentArray<T>>() );

        this->array_count++;
    }

    template<mytype T>
    [[nodiscard]] inline std::size_t get_type_index(){
        auto it = this->name_map.find(typeid(T).name());

        assert( it != this->name_map.end() && "Component must be registered" );

        return it->second.index;
    }

    [[nodiscard]] inline std::size_t get_component_count() const noexcept {
        return this->array_count;
    }


    template<mytype T>
    inline void remove_component(const Entity entity){
        this->get_component_array<T>()->entity_destroyed(entity);
    }

    inline void remove_component(const Entity entity, std::size_t component_index){
        this->arrays[component_index]->entity_destroyed(entity);
    }

    template<mytype T>
    [[nodiscard]] inline T& get_component(const Entity entity) const {
        return this->get_component_array<T>()->get_component(entity);
    }

    template<mytype T>
    inline void set_component(const Entity entity, T& component){
        this->get_component_array<T>()->insert_data(entity, component);
    }

    template<mytype T>
    inline void add_component_to_entity(const Entity entity, T& value){
        this->get_component_array<T>()->add_entity(entity, value);
    }

    inline void add_component_to_entity(const Entity entity, const std::size_t component_index){
        this->arrays[component_index]->virtual_add_entity(entity);
    }

    void destroy_entity(Entity entity){
        for(int i = 0; i < this->array_count; ++i){
            this->arrays[i]->entity_destroyed(entity);
        }
    }

    template<mytype T>
    [[nodiscard]] inline bool component_registered(const Entity entity) const noexcept {
        return this->get_component_array<T>()->entity_registered(entity);
    }

    [[nodiscard]] inline bool component_registered(const Entity entity, std::string t) const noexcept {
        auto it = this->name_map.find(t);

        assert( it != this->name_map.end() && "Type must be registered" );

        return bool{ it == this->name_map.end() } ? this->arrays[it->second.index]->entity_registered(entity) : false;
    }

    template<typename T>
    [[nodiscard]] inline std::shared_ptr<ComponentArray<T>> get_component_array() const noexcept {
        auto it = name_map.find(typeid(T).name());

        std::cout << typeid(T).name() << std::endl;

        assert( it != this->name_map.end() && "Component type must be registered before usage" );

        return std::static_pointer_cast<ComponentArray<T>>(this->arrays[it->second.index]);
    }

    void print(){
        for(const auto& it : name_map){
            it.second.print();
            std::cout << std::endl;
            this->arrays[it.second.index]->print();
            std::cout << std::endl;
        }
    }
  private:
    BaseIDGen<Component> id_gen;

    std::unordered_map<Component, TypeData> component_id_map;
    std::unordered_map<std::string, TypeData> name_map;

    std::array<std::shared_ptr<IComponentArray>, MAX_COMPONENTS> arrays;

    std::size_t array_count = 0;
};

}