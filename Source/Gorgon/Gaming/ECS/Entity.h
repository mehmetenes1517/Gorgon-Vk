#pragma once
#include<cstdint>

namespace Gorgon::ECS{

    class Entity{
        public:
        uint32_t id;
        uint32_t generation;
    };
    
};