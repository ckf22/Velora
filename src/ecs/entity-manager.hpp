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

        for(std::size_t i = 1; i < max_entities; ++i)
            this->free_ids.push(i);
    }

    [[nodiscard]] Entity create_entity() {
        const Entity e = this->get_next_id();

        if( e > this->entity_to_index.size() )
            throw std::out_of_range("EntityManager::create_entity malformed id");
        
        ( e == this->entity_to_index.size() ) ?
            this->entity_to_index.emplace_back( IndexData{} )
          : this->entity_to_index[e] = IndexData{};

        return e;
    }

    void set_index(const Entity entity, const IndexData index){
        if( entity >= this->entity_to_index.size() )
            throw std::out_of_range("EntityManager::set_index entity is not registered");

        this->entity_to_index[entity] = index;
    }

    [[nodiscard]] const IndexData& get_index(const Entity entity) const {
        if( entity >= this->entity_to_index.size() )
            throw std::out_of_range("EntityManager::set_index entity is not registered");

        return this->entity_to_index[entity];
    }

    [[nodiscard]] IndexData& operator[](const Entity entity) noexcept {
        return this->entity_to_index[entity];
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