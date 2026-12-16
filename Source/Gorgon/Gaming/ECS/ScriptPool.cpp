#include"ScriptPool.h"
#include"IScriptable.h"
namespace Gorgon::ECS{

    ScriptPool::ScriptPool(Gorgon::Gaming::Scene& scene):scene(scene){}
    ScriptPool::~ScriptPool()=default;

    void ScriptPool::Remove(const Entity& e){
        if(!Has(e)) return;
        uint32_t idx=sparse[e.id];
        uint32_t lastIdx=static_cast<uint32_t>(dense.size()-1);
        dense[idx]->destroyed();
        if(idx!=lastIdx){
            uint32_t movedId=ownerIds[lastIdx];
            dense[idx]=std::move(dense[lastIdx]);
            ownerIds[idx]=movedId;
            sparse[movedId]=idx; 
        }
        dense.pop_back();
        ownerIds.pop_back();
        sparse[e.id]=UINT32_MAX;
    }

    void ScriptPool::RunStage(ScriptStage stage,unsigned int dt){
        for(size_t i=0;i<dense.size();i++){
            auto& s=dense[i];
            switch(stage){
                case ScriptStage::ACTIVE:      s->active();        break;
                case ScriptStage::FRAME:       s->frame(dt);       break;
                case ScriptStage::RENDER:      s->render();        break;
                case ScriptStage::DESTROYED:   s->destroyed();     break;
            }
        }
    }
    void ScriptPool::Step(){
        for(auto& [data,e]: pending){
            dense.push_back(std::move(data));
            ownerIds.push_back(e.id);
            if(sparse.size()<=e.id){
                sparse.resize(e.id+1,UINT32_MAX);
            }
            sparse[ownerIds.back()]=dense.size()-1;
            dense.back()->active();
        }
        pending.clear();
    }
};