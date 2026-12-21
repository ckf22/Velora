#pragma once

#include <cstdint>
#include <limits>
#include <unordered_set>
#include <random>
#include <cassert>
#include <concepts>

#include <memory>
#include <array>
#include <vector>

namespace ecs{
    template<typename T>
    concept mytype = 
        std::is_nothrow_move_assignable_v<T> &&
        std::is_nothrow_move_constructible_v<T> &&
        std::is_nothrow_default_constructible_v<T> && 
        std::is_nothrow_destructible_v<T>;

    struct Index2d{
        std::uint32_t x = 0;
        std::uint32_t y = 0;

        [[nodiscard]] inline constexpr bool operator<(const Index2d& other) const noexcept {
            return this->x <= other.x && this->y < other.y;
        }
        [[nodiscard]] inline constexpr bool operator==(const Index2d& other) const noexcept {
            return other.x == this->x && other.y == this->y;
        }
        [[nodiscard]] inline constexpr bool operator!=(const Index2d& other) const noexcept {
            return other.x != this->x || other.y != this->y;
        }

        [[nodiscard]] inline constexpr Index2d increment(const std::uint32_t y_limit, const std::uint32_t increment_step = 1) const noexcept {
            return Index2d{
                .x = this->x + static_cast<std::uint32_t>(std::ceil(static_cast<float>(this->y+increment_step) / y_limit)-1),
                .y = (this->y + increment_step) % y_limit
            };
        }
        [[nodiscard]] inline constexpr Index2d decrement(const std::uint32_t y_limit, const std::uint32_t decrement_step = 1) const noexcept {
            return Index2d{
                .x = this->x - static_cast<std::uint32_t>(std::ceil(static_cast<float>(decrement_step) / y_limit)),
                .y = (this->y+(y_limit*((decrement_step/y_limit)+1)) - decrement_step) % y_limit
            };
        }
    };

    struct __hash_Index2d{
        [[nodiscard]] inline std::size_t operator()(const Index2d& obj) const noexcept {
            return *(reinterpret_cast<const std::size_t*>(&obj));
        }
    };

    template<typename T, std::size_t __ARRAY_SIZE = (1UL << 8)>
    class Data{
        using ARRAY = std::array<T, __ARRAY_SIZE>;
        using index_t = Index2d;
      public:
        Data(){}

        void append(const T& value){
            if( this->next_index.y % __ARRAY_SIZE == 0 ){
                this->data.emplace_back( std::move(std::make_unique<ARRAY>()) );

                // if next index is {0,0}, x should not be incremented
                this->next_index.x += ( this->next_index.y == __ARRAY_SIZE );
            }

            this->set(this->next_index, value);

            this->element_count++;
        }

        // returns index copied to removed element, if the last element was destroyed {0,0} will be returned
        //index_t remove_and_copy(index_t index){}

        [[nodiscard]] inline T& operator[](const index_t i){
            return (*this->data[i.x])[i.y];
        }

        [[nodiscard]] inline index_t get_last_index() const noexcept {
            return next_index.decrement(__ARRAY_SIZE);
        }

        [[nodiscard]] inline T& get(const index_t index) noexcept {
            return (*this->data[index.x])[index.y];
        }
        inline void set(const index_t index, const T& value) noexcept {
            (*this->data[index.x])[index.y] = value;
        }
      private:
        [[nodiscard]] inline bool check_index_validity(const index_t& value) const noexcept {
            return value.x < this->data.size() && value.y < __ARRAY_SIZE;
        }

        std::vector<std::unique_ptr<ARRAY>> data;

        // Number of slots in use
        std::size_t element_count = 0;

        index_t next_index{};
    };




    using Entity = std::uint64_t;
    
    using Component = std::uint16_t;

    using SystemID = std::uint16_t;

    template<typename T>
    struct BaseIDGenLimitsDefault{
        static constexpr T _MIN = std::numeric_limits<T>::min();
        static constexpr T _MAX = std::numeric_limits<T>::max();
    };

    template<typename T, typename _LIMITS = BaseIDGenLimitsDefault<T>, typename _HASH_T = std::hash<T>>
    class BaseIDGen{
      public:
        BaseIDGen(){
            assert(std::__is_integer<T>().__value && "T must be an integer type");

            assert( _MIN < _MAX && "_MIN must be smaller than _MAX" );
        }
        BaseIDGen(const BaseIDGen&) = default;

        BaseIDGen& operator=(const BaseIDGen&) = delete;

        [[nodiscard]] inline bool check_validity(const T value) const noexcept {
            return BaseIDGen::used_ids.find(value) != BaseIDGen::used_ids.end();
        }

        [[nodiscard]] inline T generate() noexcept {
            assert( used_ids.size() < (_MAX-_MIN) );

            T value = random_distribution(random_twister);

            while( used_ids.find(value) != used_ids.end() )
                value = random_distribution(random_twister);
            
            this->used_ids.insert(value);
            return value;
        }

        void free(const T value) noexcept {
            auto it = used_ids.find(value);

            if( it != this->used_ids.end() )
                used_ids.erase(it);
        }

      private:
        static constexpr T _MIN = _LIMITS::_MIN;
        static constexpr T _MAX = _LIMITS::_MAX;

        static std::unordered_set<T, _HASH_T> used_ids;

        static std::random_device random_device;
        static std::mt19937_64 random_twister;
        static std::uniform_int_distribution<std::mt19937_64::result_type> random_distribution;
    };

    template<typename T, typename _LIMITS, typename _HASH_T>
    std::unordered_set<T, _HASH_T> BaseIDGen<T, _LIMITS, _HASH_T>::used_ids{};

    template<typename T, typename _LIMITS, typename _HASH_T>
    std::random_device BaseIDGen<T, _LIMITS, _HASH_T>::random_device{};

    template<typename T, typename _LIMITS, typename _HASH_T>
    std::mt19937_64 BaseIDGen<T, _LIMITS, _HASH_T>::random_twister{BaseIDGen<T, _LIMITS, _HASH_T>::random_device()};

    template<typename T, typename _LIMITS, typename _HASH_T>
    std::uniform_int_distribution<std::mt19937_64::result_type> BaseIDGen<T,_LIMITS, _HASH_T>::random_distribution{
        static_cast<std::mt19937_64::result_type>(_LIMITS::_MIN), static_cast<std::mt19937_64::result_type>(_LIMITS::_MAX)
    };
}
