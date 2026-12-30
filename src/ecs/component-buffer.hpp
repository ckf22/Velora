#pragma once

#include "ecs/types.hpp"

#include <memory>


/* The 'ComponentBuffer' class allocates a block of the specified size (usually a RAM page) on the heap
 * and provides indexing. The Stack Signature is kept as small as possible to ensure the L1 cache is not
 * polluted by variables. Objects of this class are move only. Moving as in  A = std::move(B)  causes A to
 * assume ownership of B's managed heap, B to loose access to the ressources and the original ressources
 * of A to be freed.
 */


namespace ecs{



class IComponentBuffer{
    public:
    IComponentBuffer(const std::size_t element_size_, void * data_ptr_) : data_ptr{data_ptr_}, element_size{element_size_} {}

    IComponentBuffer(const IComponentBuffer&) = delete;
    IComponentBuffer& operator=(const IComponentBuffer&) = delete;

    [[nodiscard]] inline void * raw_ptr() noexcept { return this->data_ptr; }
    [[nodiscard]] inline std::size_t get_element_size() const noexcept { return this->element_size; }

    protected:
    // observing, ownership is with the ComponentBuffer
    void * data_ptr;

    // byte size as in sizeof(T)
    const std::size_t element_size;

};

template<component_typename T>
class ComponentBuffer : public IComponentBuffer {
    static inline constexpr std::size_t max_capacity = RAM_PAGE_SIZE / sizeof(T);

    public:
    ComponentBuffer() : IComponentBuffer( sizeof(T), nullptr ) {
        this->data_ptr = reinterpret_cast<void*>( this->data.get() );
    }

    ComponentBuffer(const ComponentBuffer&) = delete;
    ComponentBuffer& operator=(const ComponentBuffer&) = delete;


    [[nodiscard]] constexpr std::size_t get_max_capacity() const noexcept { return max_capacity; }


    [[nodiscard]] inline T& operator[](std::size_t index) noexcept {
        return this->data[index];
    }

    [[nodiscard]] inline T& at(std::size_t index){
        if( index < max_capacity )
            return this->data[index];
        else
            throw std::out_of_range("ComponentBuffer<...>::at");
    }

    private:
    std::unique_ptr<T[]> data{ new T[max_capacity] };
};


}