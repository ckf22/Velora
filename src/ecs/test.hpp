#pragma once

#include "src/ecs/ecs.hpp"

#include <iostream>
#include <string>

namespace ecs::test{

    void test_types(){
        std::cout << "TypeIds test:\n-------------" << std::endl;
        struct Test{
            double x;
            std::string a;
        };


        // The ids should start from 0, and repeat for the same type

        std::cout << "Id of <int>: " <<  TypeIds::get<int>() << std::endl;
        std::cout << "Id of <char>: " << TypeIds::get<char>() << std::endl;
        std::cout << "Id of <Test>: " << TypeIds::get<Test>() << std::endl;
        std::cout << "Id of <double>: " << TypeIds::get<double>() << std::endl;
        std::cout << "Id of <float>: " << TypeIds::get<float>() << std::endl;
        std::cout << "Id of <bool>: " << TypeIds::get<bool>() << std::endl;
        std::cout << "Id of <wchar_t>: " << TypeIds::get<wchar_t>() << std::endl;
        std::cout << "Id of <char>: " << TypeIds::get<char>() << std::endl;

        std::cout << "Archtype <int, Test, wchar_t>: " << TypeIds::archtype<32, int, Test, wchar_t>() << std::endl;


        std::cout << "New instance" << std::endl;
        std::cout << "Id of <bool>: " << BaseTypeIds<1>::get<bool>() << std::endl;
        std::cout << "Id of <double>: " << BaseTypeIds<1>::get<double>() << '\n' << std::endl;


        class NotDefaultConstructible{
            NotDefaultConstructible() = delete;
        };

        // The below line should produce a compiler error as the reuirements for component_typename are not met
        //std::cout << "Id of <NotDefaultConstructible>: " << ids.get<NotDefaultConstructible>() << std::endl;
    }

    void component_array_test(){
        std::cout << "ComponentArray test:\n--------------------" << std::endl;

        struct Pos{ double x = 0.1, y = 0.2, z = 0.3; };

        ComponentArray<int, Pos> test{};

        const std::size_t index = test.add_entity(0, int{2}, Pos{.x = 2, .y = 5.5, .z = -1000.5});

        std::size_t i2;

        for(int i = 1; i < 10; ++i){
            i2 = test.add_entity( i, i*2, {12,34,45} );
        }

        const std::size_t to_be_deleted = 1;
        const Entity e = *test.remove_index(to_be_deleted);

        std::cout << "Entity moved to index " << to_be_deleted << ": " << e << std::endl;

        std::cout << "New element at index " << to_be_deleted << ": <int> " << test.get<int>(to_be_deleted) << std::endl;

        std::cout << "Bool result of whether an entity needed to be copied: " << test.remove_index( test.get_used_elements()-1 ).has_value() << std::endl;
        std::cout << "Bool result of whether an entity needed to be copied: " << test.remove_index( test.get_used_elements()-1 ).has_value() << std::endl;

        std::cout << "Max Capacity: " << test.max_capacity() << ", Element byte size: " << test.element_byte_size() << std::endl;

        std::cout << "Index of element " << index << std::endl;

        std::cout << "Before modifying " << test.get<0>(index) << std::endl;

        test.get<int>(index) = 5;

        std::cout << "After modifying " << test.get<int>(index) << std::endl;
    }

    void component_manager_test(){
        ComponentManager<32> comp{};

        struct Pos{ double x = 0.1, y = 0.2, z = 0.3; };

        const IndexData i1 = comp.add_entity<int, Pos>(0, 2, {.x = 2, .y = 5.5, .z = -1000.5});
        const IndexData i2 = comp.add_entity<long, Pos>(1, 482, Pos{.x = 2, .y = 5.5, .z = -1000.5});
        const IndexData i3 = comp.add_entity<int, Pos>(2, -347, Pos{.x = 2, .y = 5.5, .z = -1000.5});

        const std::tuple<Entity, int, Pos>& data = comp.access_data<int, Pos>(i3);

        std::cout << "Saved int value of i3 " << std::get<int>(data) << std::endl;

        std::cout << "pool " << i3.pool_index << ", local " << i3.local_index << std::endl;
    }

    void ecs_test(){
        ECS<32> ecs{};
    }

    void test(){
        test_types();
        component_array_test();
        component_manager_test();
    }

}