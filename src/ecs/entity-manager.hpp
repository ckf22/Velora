#pragma once

#include "ecs/types.hpp"


namespace ecs{

template<std::size_t MaxComponents>
class EntityManager{
    public:
    using Signature = std::bitset<MaxComponents>;

    Entity add_entity(){}

    private:
};

}