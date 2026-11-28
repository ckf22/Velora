#include "ecs/ecs.hpp"

namespace ecs{
    void test(){
        EntityManager<> e{100};

        auto e1 = e.create_entity();

        auto e2 = e.create_entity();

        auto e3 = e.create_entity();

        auto e4 = e.create_entity();

        //e.print();

        e.destroy_entity(e4);

        e.set_signature(e3, 0xa9bfffff);

        //e.print();

        e4 = e.create_entity();
        
        //e.print();

        e.destroy_entity(e3);

        e3 = e.create_entity();

        ComponentManager<32> c;

        struct Position{
            double x = 0, y = 0, z = 0;
        };

        c.register_component<Position>();
        c.register_component<float>();
        c.register_component<std::string>();

        c.add_component_to_entity<Position>(e3);
        c.add_component_to_entity<Position>(e2);
        c.add_component_to_entity<float>(e2);
        c.add_component_to_entity<float>(e3);
        c.add_component_to_entity<std::string>(e3);

        c.set_component<Position>(e3, {10.22f,10.f,10.f});

        auto a = c.get_component<Position>(e3);
        std::cout << a.x << ' ' << a.y << ' ' << a.z << std::endl;

        c.print();

    }
}