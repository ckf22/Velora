#pragma once

#include "ecs/types.hpp"
#include "ecs/component-array.hpp"

namespace ecs{

template<std::size_t MaxComponents>
class ComponentManager{
    public:
    
    private:
    std::vector<std::shared_ptr<IComponentArray>> data;
};

}