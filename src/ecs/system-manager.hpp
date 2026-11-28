#include "ecs/system.hpp"

#include <memory>
#include <vector>
#include <unordered_map>

namespace ecs{


class SystemManager{
    struct SystemInfo{
        std::string type;
        std::size_t index;
        SystemID id;
    };
  public:
    SystemManager(){}

    template<typename T>
    SystemID add_system(std::shared_ptr<T> system){
        SystemInfo info{
            .type = typeid(T).name(),
            .index = this->systems.size(),
            .id = id_gen.generate()
        };

        this->system_to_info.insert(  {info.id, info}  );
        this->typename_to_info.insert(  {info.type, info}  );
        this->index_to_info.insert(  {info.index, info}  );

        this->systems.push_back(  std::move( std::static_pointer_cast<ISystem>(system) )  );

        this->next_index++;

        return info.id;
    }

    void remove_system(SystemID id){
        auto a = this->system_to_info.find(id);

        assert( a != this->system_to_info.end() );

        SystemInfo it = a->second;


        // element to be moved
        SystemInfo last_element = this->index_to_info[ this->next_index-1 ];

        // not the last element
        if(it.index != last_element.index){
            this->systems[it.index] = std::move( this->systems[last_element.index] );
            this->systems[last_element.index].reset();

            last_element.index = it.index;

            this->index_to_info[it.index] = last_element;
            this->system_to_info[last_element.id].index = last_element.index;
            this->typename_to_info[last_element.type].index = last_element.index;
        }

        this->index_to_info.erase(last_element.index);

        this->typename_to_info.erase(it.type);
        this->system_to_info.erase(it.id);
    }

    template<typename T>
    void remove_system(){
        std::string t = typeid(T).name();

        auto it = this->typename_to_info.find(t);

        assert( it != this->typename_to_info.end() );

        this->remove_system( it->second.id );
    }

    void execute(std::chrono::nanoseconds dt) noexcept {
        for(auto& it : this->systems){
            it->execute(dt);
        }
    }

    void execute(std::chrono::nanoseconds dt, std::vector<SystemID> ids){
        for(auto& it : ids){
            auto it2 = this->system_to_info.find(it);

            assert( it2 != this->system_to_info.end() );

            this->systems[ it2->second.index ]->execute(dt);
        }
    }

    

    BaseIDGen<SystemID> id_gen{};

    std::unordered_map<SystemID, SystemInfo> system_to_info;
    std::unordered_map<std::string, SystemInfo> typename_to_info;
    std::unordered_map<std::size_t, SystemInfo> index_to_info;

    std::vector<std::shared_ptr<ISystem>> systems;
    std::size_t next_index = 0;
};

}