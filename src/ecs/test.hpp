#include "ecs/ecs.hpp"

namespace ecs{
    void test(){

        struct Position{
            double x = 0, y = 0, z = 0;
        };


        ECS<32> ecs;

        ecs.register_component<Position>();
        ecs.register_component<std::string>();
        ecs.register_component<float>();
        ecs.register_component<long>();        
        auto e1 = ecs.create_entity();

        std::bitset<32> s;
        s[0] = true;
        s[3] = true;
        ecs.update_components(e1, s);

        ecs.add_component_to_entity<float>(e1);

        Position p{-45738.43, .1234567, 456407};
        ecs.set_component<Position>(e1, p);


        auto e2 = ecs.create_entity();

        ecs.add_component_to_entity<std::string>(e2);
        ecs.add_component_to_entity<long>(e2);
        

        auto e3 = ecs.create_entity();

        ecs.add_component_to_entity<Position>(e3);

        ecs.remove_component_from_entity<long>(e1);

        auto e4 = ecs.create_entity();

        ecs.add_component_to_entity<long>(e4);



        auto& ref = ecs.get_component<Position>(e1);

        std::cout << ref.x << '/' << ref.y << '/' << ref.z << std::endl;


        ecs.destroy_entity(e1);

        ecs.print();
    }
}