#pragma once

#include <cstdint>
#include <concepts>
#include <atomic>
#include <cstddef>
#include <type_traits>
#include <bitset>

/* ECS by Conrad Britsch
 * This header defines types and basic constants for the ECS.
 * 
 *
 */

namespace ecs{

    using Entity = std::uint64_t;

    using ComponentID = std::uint16_t;

    using SystemID = std::uint16_t;

    constexpr inline std::size_t RAM_PAGE_SIZE = 4096;


    // Used for the component (data) types
    template<typename T>
    concept component_typename = 
        std::is_nothrow_default_constructible_v<T> &&
        std::is_nothrow_move_constructible_v<T> &&
        std::is_nothrow_move_assignable_v<T> &&
        std::is_nothrow_destructible_v<T> &&
        std::is_nothrow_swappable_v<T> &&
        (!std::is_const_v<T>) &&
        (!std::is_volatile_v<T>);



    // Pool index is a global array of Component Arrays
    struct IndexData{
        std::size_t pool_index;
        std::size_t local_index;
    };

    // the template exists so multiple id-instances can be created

    template<std::size_t instance_id>
    class BaseTypeIds{
        public:

        template<std::size_t MaxComponents, component_typename ... Ts>
        [[nodiscard]] static std::bitset<MaxComponents> archetype(){
            std::bitset<MaxComponents> result{};

            ( ( result.set(get<Ts>()) ), ... );

            return result;
        }

        template <component_typename T>
        [[nodiscard]] static inline ComponentID get() noexcept {
            using Type = std::remove_cv_t<std::remove_reference_t<T>>;
            static const ComponentID id = next_id();
            return id;
        }

        private:

        [[nodiscard]] static inline ComponentID next_id() noexcept {
            static std::atomic<ComponentID> next{0};
            return next.fetch_add(1, std::memory_order_relaxed);
        }

    };

    using TypeIds = BaseTypeIds<0>;
}