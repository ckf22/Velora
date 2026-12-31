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

        std::cout << "Archtype <int, Test, wchar_t>: " << TypeIds::archetype<32, int, Test, wchar_t>() << std::endl;


        std::cout << "New instance" << std::endl;
        std::cout << "Id of <bool>: " << BaseTypeIds<1>::get<bool>() << std::endl;
        std::cout << "Id of <double>: " << BaseTypeIds<1>::get<double>() << '\n' << std::endl;


        class NotDefaultConstructible{
            NotDefaultConstructible() = delete;
        };

        // The below line should produce a compiler error as the reuirements for component_typename are not met
        //std::cout << "Id of <NotDefaultConstructible>: " << ids.get<NotDefaultConstructible>() << std::endl;
    }

    void component_buffer_test(){
        std::cout << "ComponentBuffer test:\n---------------------" << std::endl;

        struct Pos{double x = 0.1, y, z;};

        ComponentBuffer<Pos> t{};

        std::cout << "Default initialisation: " << t[5].x << std::endl;

        t[5].x = 100;

        std::cout << "Changed value: " << t[5].x << std::endl;

        // should throw an error
        try{
            const auto ignore = t.at(100);
        } catch( const std::exception& e ){
            std::cout << e.what() << std::endl;
        }
    }

    void component_array_test(){
        std::cout << "ArchetypeManager test:\n---------------------" << std::endl;
        struct Pos{ double x = 0.1, y = 0.2, z = 0.3; };

        ArchetypeManager<32, int, std::string, long, Pos> comp{};

        std::size_t index = comp.add_entity(0, -100, "Test Str3", 5, {});

        std::cout << "Saved str at index " << index << ": '" << comp.get<std::string>(index) << '\'' << std::endl;

        std::string * data_ptr = comp.get_type_array<std::string>(0);
        std::cout << "same string via underlying array: '" << data_ptr[index] << '\'' << std::endl;

        void * data_ptr2 = comp.get_type_array( TypeIds::get<std::string>() )[0];

        std::cout << "the same string yet again via ComponentID: '" << ((std::string*)data_ptr2)[index] << '\'' << std::endl;

        std::size_t last_index;
        for(Entity e = 2; e < 12; ++e){
            last_index = comp.add_entity(e, e*-2, std::string{static_cast<char>(e-2+'a')}, 100, Pos{});
        }

        for(int i = 0; i < comp.get_entity_count(); ++i)
            std::cout << "index " << i << " , entity " << comp.entity_at_index(i) << std::endl;

        std::cout << comp.get<std::string>(last_index) << std::endl;

        std::cout << "Removing at index 0 " << std::endl;

        std::optional<Entity> e = comp.remove_at_index(0);

        std::cout << "Entity " << *e << " was copied" << std::endl;

        std::cout << comp.get<std::string>(0) << std::endl;

        for(int i = 0; i < comp.get_entity_count(); ++i)
            std::cout << "index " << i << " , entity " << comp.entity_at_index(i) << std::endl;

        // removing the last element a few times
        for( int i = last_index-1; i > last_index - 4; i-- ){
            std::cout << "Bool result whether an Entity needed to be moved: " << comp.remove_at_index(i).has_value() << std::endl;
        }

        for(int i = 0; i < comp.get_entity_count(); ++i)
            std::cout << "index " << i << " , entity " << comp.entity_at_index(i) << std::endl;

        for(int i = 0; i < 80; ++i){
            last_index = comp.add_entity(i+20, (int)i, std::string{"Test string "}+std::to_string(i), i*2, Pos{});
        }

        for(int i = 10; i < 90; i += 8){
            std::cout << "Bool result whether an Entity needed to be moved: " << comp.remove_at_index(i).has_value() << std::endl;
        }

        std::cout << "Entity count: " << comp.get_entity_count() << std::endl;

        //for(int i = 0; i < comp.get_entity_count(); ++i)
        //    std::cout << "index " << i << " , entity " << comp.entity_at_index(i) << std::endl;
    }

    void component_manager_test(){
        std::cout << "\nComponentManager test:\n----------------------" << std::endl;

        struct Pos{ double x = 0.1, y = 0.2, z = 0.3; };
        struct Health{ float h; };
        struct VeryLarge{ double arr[16]; };

        ComponentManager<32> comp{};

        IndexData i1, i2, i3;

        std::cout << "Index of first Entity: " << (i1 = comp.add_entity<Pos, Health, std::string>(0, Pos{}, Health{1.0}, "test string i1")) << std::endl;
        std::cout << "Index of second Entity: " << (i2 = comp.add_entity<Pos, Health>(1, Pos{}, Health{1.0})) << std::endl;
        std::cout << "Index of third Entity: " << (i3 = comp.add_entity<Pos, Health, std::string>(2, Pos{}, Health{1.01}, "string i3")) << std::endl;

        IndexData ignore;
        for(int i = 3; i < 13; ++i){
            ignore = comp.add_entity<Pos, Health, std::string>(i, {}, {.1f*i}, "str");
        }

        std::cout << "Saved string of i1  " << comp.get<std::string>(i1) << std::endl;
        std::cout << "Saved Pos of i2  " << comp.get<Pos>(i2).x << std::endl;
        std::cout << "Saved Health of i3  " << comp.get<Health>(i3).h << std::endl;

        std::cout << "Entity " << *comp.remove_at_index(i1) << " moved to index " << i1 << std::endl;

        std::cout << "\n\nTesting indexing\n-----------------\n\n" << std::endl;

        for(int i = 20; i < 100; ++i){
            VeryLarge app{};
            app.arr[0] = 0.1 * i;
            ignore = comp.add_entity<VeryLarge>(i,std::move(app));
        }

        std::cout << comp.get<VeryLarge>(ignore).arr[0] << std::endl;
    }

    void ecs_test(){
        // exists so potential errors in templated scopes will be detected
        ECS<32> ecs{};
    }

    void test(){
        //test_types();
        //component_buffer_test();
        //component_array_test();
        component_manager_test();
    }

}