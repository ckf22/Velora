#pragma once

#include "ecs/types.hpp"

#include <memory>
#include <stdexcept>
#include <tuple>
#include <optional>

/* The 'ComponentArray' class allocates a block of the specified size (usually a RAM page) on the heap
 * and provides indexing. The Stack Signature is kept as small as possible to ensure the L1 cache is not
 * polluted by variables. Objects of this class are move only. Moving as in  A = std::move(B)  causes A to
 * assume ownership of B's managed heap, B to loose access to the ressources and the original ressources
 * of A to be freed.
 */

namespace ecs{

class IComponentArray{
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
};

}