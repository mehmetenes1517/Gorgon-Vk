#pragma once

#include<vector>
#include<cstdint>
#include"Entity.h"

namespace Gorgon::ECS{

    class EntityAllocator
    {
        protected:
            std::vector<uint32_t> generations;// id -> generation
            std::vector<uint32_t> freeIds;//ids that are freed before

        public:
            Entity Create();
            void Remove(const Entity& e);
            bool isValid(const Entity& e) const; 
    };
};