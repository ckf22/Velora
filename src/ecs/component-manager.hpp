#pragma once

#include <vector>
#include <bitset>
#include <unordered_map>

#include "ecs/types.hpp"
#include "ecs/archetype-manager.hpp"

namespace ecs{

template<std::size_t MaxComponents>
class ComponentManager{

    using Signature = std::bitset<MaxComponents>;
    inline static constexpr const std::size_t npos = static_cast<std::size_t>(-1);
/*
    public:

    ComponentManager(){
        this->arrays.reserve(100);
    }

    template<component_typename ... Ts>
    [[nodiscard]] inline IndexData add_entity(const Entity e, Ts&& ... values ){
        const std::size_t array_index = this->get_index_from_archtype<Ts...>();

        std::shared_ptr< ComponentArray<Ts...> > array{ std::move(this->get_component_array<Ts...>(array_index)) };

        return IndexData{
            .pool_index = array_index,
            .local_index = array->add_entity(e, std::forward<Ts>(values)...)
        };
    }


    template<component_typename ... Ts>
    [[nodiscard]] inline std::tuple<Entity, Ts...>& access_data(const IndexData index) {
        std::shared_ptr< ComponentArray<Ts...> > array{ std::move(this->get_component_array<Ts...>(index.pool_index)) };

        return array->at( index.local_index );
    }


    private:

    template<component_typename ... Ts>
    [[nodiscard]] inline std::shared_ptr< ComponentArray<Ts...> > get_component_array( std::size_t index ) noexcept {
        return std::static_pointer_cast< ComponentArray<Ts...> >( this->arrays[index] );
    }


    // create a new ComponentArray should none exist
    template<component_typename ... Ts>
    [[nodiscard]] inline std::size_t get_index_from_archtype(){
        const Signature s = TypeIds::archtype<MaxComponents, Ts...>();
        const std::size_t result = this->get_index_from_archtype( s );

        if( result != npos )
            return result;

        // Appending new ComponentArray
        std::shared_ptr<ComponentArray<Ts...>> append{ std::make_shared<ComponentArray<Ts...>>() };

        arrays.emplace_back( std::move(append) );

        this->signature_to_index.insert({ s, this->arrays.size()-1 });

        return arrays.size() - 1;
    };

    [[nodiscard]] inline std::size_t get_index_from_archtype(Signature s){
        const auto it = this->signature_to_index.find(s);

        const std::size_t result = 
            (it == this->signature_to_index.end()) ?
            npos : it->second;

        return result;
    };


    std::unordered_map<Signature, std::size_t> signature_to_index;

    std::vector<std::shared_ptr<IComponentArray>> arrays;
*/
};

}