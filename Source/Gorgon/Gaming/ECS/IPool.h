#pragma once
#include"Entity.h"
#include<iostream>
namespace Gorgon::ECS{

    /// Type independent interface of the component pools.
    class IPool{
        public:
        virtual ~IPool()=default;
        /// Removes the component of the entity.
        virtual void Remove(const Entity& e){}
        /// Returns whether the entity has a component in this pool.
        virtual bool Has(const Entity& e){return false;}
        /// Returns the number of components.
        virtual size_t size() const{ return 0;}
    };
};