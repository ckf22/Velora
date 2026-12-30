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

class IArchetypeManager{
    public:

    // Returns a casted pointer to the underlying RAM page
    template<component_typename T>
    [[nodiscard]] inline T * get_type_array(){
        return reinterpret_cast<T*>( this->get_type_array( TypeIds::get<T>() ) );
    }

    [[nodiscard]] inline void * get_type_array(const ComponentID component){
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

template<component_typename ... Ts>
class ArchetypeManager : public IArchetypeManager {
    public:

    ArchetypeManager() : IArchetypeManager() {
        this->component_id_to_index.clear();

        this->buffers.reserve(sizeof...(Ts));

        std::size_t i = 0;

        ([&]{
            std::shared_ptr< ComponentBuffer<Ts> > array{ std::make_shared<ComponentBuffer<Ts>>() };

            this->max_capacity = std::min(array->get_max_capacity(), this->max_capacity);

            this->component_id_to_index.insert({TypeIds::get<Ts>(), i});

            this->buffers.emplace_back( std::move(std::static_pointer_cast<IComponentBuffer>(std::move(array))) );

            i += 1;
        } (), ...);
    }
    

    // Returns the local index of the new entity
    [[nodiscard]] std::size_t add_entity(const Entity e, Ts&& ... values){
        std::size_t index = this->entity_count;

        ([&]{
            std::shared_ptr< ComponentBuffer<Ts> > buffer{ std::move(this->get_buffer<Ts>()) };

            (*buffer)[index] = values;
        } (), ...);

        (*this->index_to_entity)[index] = e;

        entity_count += 1;

        return index;
    }

    // Destroys the entity at that index, (copies the last element into the slot and returns the Entity moved to this location)
    [[nodiscard]] std::optional<Entity> remove_at_index(const std::size_t index){

        std::optional<Entity> result;

        const std::size_t last = this->entity_count - 1;

        if( index != last ){
            result = (*this->index_to_entity)[ last ];

            (*this->index_to_entity)[index] = (*this->index_to_entity)[ last ];

            // copying all components from last index to the index to be removed,
            // in order to maintain memory density
            ([&]{
                std::shared_ptr< ComponentBuffer<Ts> > buffer{  std::move( this->get_buffer<Ts>() )  };

                // Swapping is faster because the last element will need to be overwritten anyway
                std::swap( (*buffer)[index], (*buffer)[last] );
            } (), ...);
        }

        // Default initialising every member of last index
        ([&]{
            (*this->get_buffer<Ts>())[ last ] = std::move(Ts{});
        } (), ...);
        (*this->index_to_entity)[ last ] = 0;

        this->entity_count -= 1;

        return result;
    }

    private:

    // TEMP 
    std::size_t max_capacity;
};



/*class IComponentArray{
    protected:
    [[nodiscard]] virtual inline void * data_ptr() noexcept = 0;

    [[nodiscard]] virtual inline void * get_ptr_to_index(std::size_t index) = 0;
};

template<component_typename ... Ts>
    requires (sizeof...(Ts) > 0)
class ComponentArray : public IComponentArray {

    using Tuple = std::tuple<Entity, Ts...>;
    static constexpr std::size_t element_count = RAM_PAGE_SIZE / sizeof( Tuple );
  public:
    //
    ComponentArray(){}
    ComponentArray(const ComponentArray&) = delete;
    ComponentArray& operator=(const ComponentArray&) = delete;

    ComponentArray(ComponentArray&& other){
        this->data = std::move( other.data() );
        this->used_elements = other.used_elements;

        other.used_elements = 0;
    }
    ComponentArray& operator=(ComponentArray&& other){
        this->data = std::move( other.data() );
        this->used_elements = other.used_elements;

        other.used_elements = 0;
    }

    [[nodiscard]] constexpr std::size_t max_capacity() const noexcept { return element_count; }
    [[nodiscard]] constexpr std::size_t element_byte_size() const noexcept { return sizeof(Tuple);  }

    [[nodiscard]] std::size_t get_used_elements() const noexcept { return this->used_elements; }

    template<std::size_t MaxComponents>
    [[nodiscard]] std::bitset<MaxComponents> get_archtype() const noexcept { return TypeIds::archtype<MaxComponents, Ts...>(); }



    // Returns index of the entity
    [[nodiscard]] std::size_t add_entity(const Entity entity, Ts&& ... elements) {
        if( used_elements >= element_count )
            throw std::out_of_range("Capacity already exhausted");

        this->data[ this->used_elements ] = std::move( std::make_tuple(entity, std::forward<Ts>(elements)...) );

        this->used_elements++;

        return this->used_elements - 1;
    }

    // in order to maintain memory density, the last element is copied to the position of the 
    // element to be deleted (at position <index>). Should the last element be removed, the
    // return variable will no be initialised with an Entity
    [[nodiscard]] std::optional<Entity> remove_index(std::size_t index){
        if( index >= this->used_elements )
            throw std::out_of_range("'ComponentArray::remove_index' failed");

        std::optional<Entity> result;

        if( index == this->used_elements - 1 ){

            this->data[ index ] = std::tuple<Entity, Ts...>{};

        } else {

            this->data[ index ] = std::move( this->data[this->used_elements-1] );

            this->data[ this->used_elements - 1 ] = std::tuple<Entity, Ts...>{};

            result = this->used_elements - 1;

        }

        this->used_elements -= 1;

        return result;
    }

    // no bounds checking
    [[nodiscard]] inline Tuple& operator[](const std::size_t i) noexcept {
        return this->data[i];
    }

    template<component_typename T>
    [[nodiscard]] inline T& get(std::size_t i) noexcept {
        return std::get<T>( this->data[i] );
    }

    template<std::size_t I>
    [[nodiscard]] inline std::tuple_element_t<I+1, Tuple>& get(const std::size_t i) noexcept {
        return std::get<I+1>( this->data[i] );
    }


    [[nodiscard]] inline Tuple& at(const std::size_t i){
        if(i < this->used_elements)
            return data[i];
        throw std::out_of_range("");
    }



    [[nodiscard]] virtual inline void * get_ptr_to_index(std::size_t index) override {
        return reinterpret_cast<void*>( & this->data[index]  );
    }

    [[nodiscard]] inline void * data_ptr() noexcept override { return reinterpret_cast<void*>(data.get()); }
  private:

    std::unique_ptr<Tuple[]> data{ new Tuple[element_count] };

    std::size_t used_elements = 0;
};*/

}