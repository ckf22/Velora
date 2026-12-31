#pragma once

#include <vector>
#include <bitset>
#include <unordered_map>

#include "ecs/types.hpp"
#include "ecs/archetype-manager.hpp"


/* 
 * This class is responsible for the management of all saved component data. It manages the different ArchetypeManagers
 * and takes care of runtime alteration of ComponentTypes of Entities
 * 
 */


namespace ecs{

template<std::size_t MaxComponents>
class ComponentManager{

    using Signature = std::bitset<MaxComponents>;
    inline static constexpr std::size_t npos = static_cast<std::size_t>(-1);

    public:

    ComponentManager(){
        this->arrays.reserve(100);
    }


    template<component_typename ... Ts>
    [[nodiscard]] inline IndexData add_entity(const Entity e, Ts&& ... values ){
        const std::size_t array_index = this->get_index_from_archtype<Ts...>();

        std::shared_ptr< ArchetypeManager<MaxComponents,Ts...> > array{ std::move(this->get_component_array<Ts...>(array_index)) };

        return IndexData{
            .pool_index = array_index,
            .local_index = array->add_entity(e, std::forward<Ts>(values)...)
        };
    }


    // THIS USES VIRTUAL FUNCTION, avoid if possible
    [[nodiscard]] inline std::optional<Entity> remove_at_index(const IndexData index) {
        return this->arrays[ index.pool_index ]->remove_at_index(index.local_index);
    }


    template<component_typename T>
    [[nodiscard]] inline T& get(const IndexData index){
        return this->arrays[index.pool_index]->template get<T>(index.local_index);
    }

    template<component_typename ... Ts>
    [[nodiscard]] inline std::tuple<Entity, Ts&...> get_multiple(const IndexData index){
        auto& array = this->arrays[ index.pool_index ];
        return std::tuple<Entity, Ts&...>{ array->get_entity_at_index(index.local_index), array->template get<Ts>(index.local_index)... };
    }

    // This function will throw an exception should no Archetype manager
    // of the subsequently newly generated archetype exist
    [[nodiscard]] inline IndexData add_components_to_entity(const IndexData index, const Signature s){
        // Generate new signature

        // call virtual function and have it add an entity

        // have templated function signature_old & sinature_new and copy iterate every
        // template-specified type, when the bitwise & evaluates to true, move the type over

        // clear old entity
    }

    private:

    template<component_typename ... Ts>
    [[nodiscard]] inline std::shared_ptr< ArchetypeManager<MaxComponents,Ts...> > get_component_array( std::size_t index ) noexcept {
        return std::static_pointer_cast< ArchetypeManager<MaxComponents,Ts...> >( this->arrays[index] );
    }


    // create a new ComponentArray should none exist
    template<component_typename ... Ts>
    [[nodiscard]] inline std::size_t get_index_from_archtype(){
        const Signature s = TypeIds::archetype<MaxComponents, Ts...>();
        const std::size_t result = this->get_index_from_archtype( s );

        if( result != npos )
            return result;

        // Appending new ComponentArray
        std::shared_ptr<ArchetypeManager<MaxComponents,Ts...>> append{ std::make_shared<ArchetypeManager<MaxComponents,Ts...>>() };

        arrays.emplace_back( std::move(append) );

        this->signature_to_index.insert({ s, this->arrays.size()-1 });

        return arrays.size() - 1;
    };


    [[nodiscard]] inline std::size_t get_index_from_archtype(Signature s){
        const auto it = this->signature_to_index.find(s);            

        return (it == this->signature_to_index.end()) ?
            npos : it->second;;
    };


    std::unordered_map<Signature, std::size_t> signature_to_index;

    std::vector< std::shared_ptr<IArchetypeManager<MaxComponents>> > arrays;

};

}