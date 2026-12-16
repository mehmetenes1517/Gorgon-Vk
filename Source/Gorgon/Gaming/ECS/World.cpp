#include"World.h"
namespace Gorgon::ECS{

    void World::FlushEntities(){
        for (size_t i=0; i<toDestroy.size();i++)
        {
            auto&e =toDestroy[i];
            if(!entityAllocator.isValid(e))continue;
            for (auto& pool:componentPools)
            {
                if(pool->Has(e)) pool->Remove(e);
            }
            scriptPool.Remove(e);
        }
        toDestroy.clear();
    }
    void World::RemoveEntity(const Entity& e){
        toDestroy.push_back(e);
    }
    Entity World::CreateEntity(){
        return entityAllocator.Create();
    }
    void World::Step(unsigned int delta){
        scriptPool.Step();
        FlushEntities();
    }
    bool World::Has(const Entity& e){
        if(!entityAllocator.isValid(e)) return false;
        return true;
    }
    void World::RunScriptStage(ScriptStage stage,unsigned int dt){
        scriptPool.RunStage(stage,dt);
    }
};