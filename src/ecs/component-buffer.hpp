#pragma once

#include "ecs/types.hpp"

#include <memory>
#include <vector>

// TEMP
#include <iostream>


/* The 'ComponentBuffer' class allocates a block of the specified size (usually a RAM page) on the heap
 * and provides indexing. The Stack Signature is kept as small as possible to ensure the L1 cache is not
 * polluted by variables. Objects of this class are move only. Moving as in  A = std::move(B)  causes A to
 * assume ownership of B's managed heap, B to loose access to the ressources and the original ressources
 * of A to be freed.
 */


namespace ecs{



class IComponentBuffer{
    public:
    IComponentBuffer(const std::size_t element_size_, std::vector<void*> data_ptr_) : data_ptr{data_ptr_}, element_size{element_size_} {}

    IComponentBuffer(const IComponentBuffer&) = delete;
    IComponentBuffer& operator=(const IComponentBuffer&) = delete;

    [[nodiscard]] inline const std::vector<void*>& raw_ptr() noexcept { return this->data_ptr; }
    [[nodiscard]] inline std::size_t get_element_size() const noexcept { return this->element_size; }

    protected:
    // observing, ownership is with the ComponentBuffer
    std::vector<void*> data_ptr;

    // byte size as in sizeof(T)
    const std::size_t element_size;

};

template<component_typename T>
class ComponentBuffer : public IComponentBuffer {
    static inline constexpr std::size_t max_capacity = RAM_PAGE_SIZE / sizeof(T);

    public:
    ComponentBuffer() : IComponentBuffer( sizeof(T), {} ) {
        this->data.emplace_back( new T[max_capacity] );

        this->data_ptr = {reinterpret_cast<void*>( this->data[0].get() )};
    }

    ComponentBuffer(const ComponentBuffer&) = delete;
    ComponentBuffer& operator=(const ComponentBuffer&) = delete;


    [[nodiscard]] constexpr std::size_t get_max_capacity() const noexcept { return max_capacity; }


    [[nodiscard]] inline T& operator[](const std::size_t index) noexcept {
        return this->data[ index/max_capacity ][ index%max_capacity ];
    }

    [[nodiscard]] inline T& at(const std::size_t index){
        if( index < max_capacity )
            return this->operator[](index);
        else
            throw std::out_of_range("ComponentBuffer<...>::at");
    }

    // Returns a read/write reference to the specified index. Should this index be out_of_range a new allocation is made
    [[nodiscard]] inline T& new_element(const std::size_t index){
        if( index / max_capacity > this->data.size() )
            throw std::out_of_range("ComponentBuffer::new_element: index too far off");
        
        if( index / max_capacity == this->data.size() ){
            this->data.emplace_back( new T[max_capacity] );

            this->data_ptr.push_back( reinterpret_cast<void*>(this->data[this->data.size()-1].get()) );
        }

        //std::cout << "Indexing " << typeid(T).name() << " at " << index / max_capacity << "/" << index % max_capacity << std::endl;

        return this->operator[](index);
    }

    void index_destroyed(const std::size_t index){
        if( index == 0 )
            return;
        
        // the first (last remaining) element of a page
        if( index / max_capacity != (index-1) / max_capacity ){
            this->data.pop_back();
            this->data_ptr.pop_back();
        }
    }

    private:
    std::vector< std::unique_ptr<T[]> > data;
};


}