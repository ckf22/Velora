#pragma once

#include "ecs/types.hpp"

#include <queue>
#include <vector>


namespace ecs{

template<std::size_t MaxComponents>
class EntityManager{
    public:
    using Signature = std::bitset<MaxComponents>;

    EntityManager(std::size_t max_entities){
        this->entity_to_index.reserve(max_entities);

        for(std::size_t i = 0; i < max_entities; ++i)
            this->free_ids.push(i);
    }

    private:

    [[nodiscard]] inline Entity get_next_id() {
        const Entity id = this->free_ids.front();

        this->free_ids.pop();

        return id;
    }

    inline void free_id(const Entity id) {
        this->free_ids.push(id);
    }

    std::queue<Entity> free_ids;

    // To be indexed with the entity id as in entity_to_index[ <Entity> ]
    std::vector<IndexData> entity_to_index;
};

}