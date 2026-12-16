#include"EntityAllocator.h"
namespace Gorgon::ECS{

    Entity EntityAllocator::Create(){
        if(freeIds.size()>0){
            size_t entityId=freeIds.back();
            Entity e=Entity{static_cast<uint32_t>(entityId),generations[entityId]};
            return e;
        }
        Entity e=Entity{static_cast<uint32_t>(generations.size()),0};
        generations.resize(generations.size()+1);
        return e;
    }
    void EntityAllocator::Remove(const Entity& e){
        if(!isValid(e)) return;
        ++generations[e.id];
        freeIds.push_back(e.id);
    }
    bool EntityAllocator::isValid(const Entity& e) const{
        return generations[e.id] == e.generation; 
    } 
};