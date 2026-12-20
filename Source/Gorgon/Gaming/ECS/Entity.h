#pragma once
#include<cstdint>

namespace Gorgon::ECS{

    /// Lightweight handle that identifies an entity.
    class Entity{
        public:
        /// Index of the entity, reused after the entity is destroyed.
        uint32_t id;
        /// Incremented when the entity is destroyed, detects outdated handles.
        uint32_t generation;
    };
    
};