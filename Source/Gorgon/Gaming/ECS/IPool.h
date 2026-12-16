#pragma once
#include"Entity.h"
#include<iostream>
namespace Gorgon::ECS{

    class IPool{
        public:
        virtual void Remove(const Entity& e){}
        virtual bool Has(const Entity& e){return false;}
        virtual size_t size() const{ return 0;}
    };
};