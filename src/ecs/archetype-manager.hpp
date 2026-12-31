#pragma once

#include "ecs/types.hpp"
#include "ecs/component-buffer.hpp"

#include <memory>
#include <stdexcept>
#include <vector>
#include <tuple>
#include <unordered_map>
#include <optional>
#include <iostream>

/*
 * The 'ArchetypeManager' class forms the struct in the structure of arrays. It manages the components 
 * of all entities of a particular archetype specified in the template. The class is responsible for higher operations, such as
 * inserting data of a new Entity, ensuring memory density when one Entity is removed, managing allocations
 * via the ComponentBuffers.
 * Furthermore this is the API used by Systems and must therefore work with only the types provided by the System,
 * not the entire archetype.
 * 
 * Internally all components of a given Entity are saved at the same index in the ComponentBuffers, 
 * an additional map saves the entity at a given index as follows: index_to_entity[<index>] 
 * return the EntityID of the Entity saved at <index>
 */


namespace ecs{

template<std::size_t MaxComponents>
class IArchetypeManager{
    public:

    // Returns a casted pointer to the underlying RAM page
    template<component_typename T>
    [[nodiscard]] inline T* get_type_array(const std::size_t page_index){
        return reinterpret_cast<T*>( this->get_type_array( TypeIds::get<T>() )[page_index] );
    }

    [[nodiscard]] inline const std::vector<void*>& get_type_array(const ComponentID component){
        const auto it = this->component_id_to_index.find( component );

        if( it == this->component_id_to_index.end() )
            throw std::out_of_range("ComponentArray::get_buffer");

        return this->buffers[it->second]->raw_ptr();
    }

    template<component_typename T>
    [[nodiscard]] inline T& get(const std::size_t index){
        return (*this->get_buffer<T>())[index];
    }

    [[nodiscard]] inline Entity get_entity_at_index(const std::size_t index){
        return (*this->index_to_entity)[index];
    }

    [[nodiscard]] inline std::size_t get_entity_count() const noexcept {
        return this->entity_count;
    }

    [[nodiscard]] inline Entity entity_at_index(const std::size_t index) const {
        return (*this->index_to_entity)[ index ];
    }

    [[nodiscard]] virtual std::optional<Entity> remove_at_index(const std::size_t index) = 0;

    [[nodiscard]] virtual inline std::size_t typeless_add_entity(const Entity e) = 0;


    protected:

    template<component_typename T>
    [[nodiscard]] std::shared_ptr< ComponentBuffer<T> > get_buffer() {
        const auto it = this->component_id_to_index.find( TypeIds::get<T>() );

        if( it == this->component_id_to_index.end() )
            throw std::out_of_range("IArchetypeManager::get_buffer");
        
        return std::static_pointer_cast< ComponentBuffer<T> >( this->buffers[it->second] );
    }

    std::unordered_map<ComponentID, std::size_t> component_id_to_index{};

    std::vector<std::shared_ptr<IComponentBuffer>> buffers;

    std::unique_ptr<ComponentBuffer<Entity>> index_to_entity { std::move(std::make_unique<ComponentBuffer<Entity>>()) };

    std::size_t entity_count = 0;
};

template<std::size_t MaxComponents, component_typename ... Ts>
class ArchetypeManager : public IArchetypeManager<MaxComponents> {
    public:

    ArchetypeManager() : IArchetypeManager<MaxComponents>() {
        this->component_id_to_index.clear();

        this->buffers.reserve(sizeof...(Ts));

        std::size_t i = 0;

        ([&]{
            std::shared_ptr< ComponentBuffer<Ts> > array{ std::make_shared<ComponentBuffer<Ts>>() };

            this->component_id_to_index.insert({TypeIds::get<Ts>(), i});

            this->buffers.emplace_back( std::move(std::static_pointer_cast<IComponentBuffer>(std::move(array))) );

            i += 1;
        } (), ...);
    }


    [[nodiscard]] inline std::size_t typeless_add_entity(const Entity e) override {
        const std::size_t index = this->entity_count;

        ([&]{
            std::shared_ptr< ComponentBuffer<Ts> > buffer{ std::move(this->template get_buffer<Ts>()) };

            std::ignore = buffer->new_element(index);
        } (), ...);

        this->index_to_entity->new_element(index) = e;

        this->entity_count++;

        return index;
    }
    

    // Returns the local index of the new entity
    [[nodiscard]] std::size_t add_entity(const Entity e, Ts&& ... values){
        //if( this->entity_count >= this->max_capacity )
        //    throw std::out_of_range("ArchetypeManager::add_entity(): Capacity exhausted");

        const std::size_t index = this->entity_count;

        ([&]{
            std::shared_ptr< ComponentBuffer<Ts> > buffer{ std::move(this->template get_buffer<Ts>()) };

            buffer->new_element(index) = values;
        } (), ...);

        this->index_to_entity->new_element(index) = e;

        this->entity_count += 1;

        return index;
    }

    // Destroys the entity at that index, (copies the last element into the slot and returns the Entity moved to this location)
    [[nodiscard]] std::optional<Entity> remove_at_index(const std::size_t index) override {

        std::optional<Entity> result;

        const std::size_t last = this->entity_count - 1;

        if( index != last ){
            result = (*this->index_to_entity)[ last ];

            (*this->index_to_entity)[index] = (*this->index_to_entity)[ last ];

            // copying all components from last index to the index to be removed,
            // in order to maintain memory density
            ([&]{
                std::shared_ptr< ComponentBuffer<Ts> > buffer{  std::move( this->template get_buffer<Ts>() )  };

                // Swapping is faster because the last element will need to be overwritten anyway
                (*buffer)[index] = std::move( (*buffer)[last] );
            } (), ...);
        }

        // Default initialising every member of last index
        ([&]{
            (*this->template get_buffer<Ts>())[ last ] = std::move(Ts{});
        } (), ...);
        (*this->index_to_entity)[ last ] = 0;

        this->entity_count -= 1;

        return result;
    }

    private:

};

}