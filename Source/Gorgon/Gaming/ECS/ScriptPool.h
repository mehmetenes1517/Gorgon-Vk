#pragma once
#include"Entity.h"
#include<vector>
#include<memory>
#include<cstdint>

namespace Gorgon::Gaming{
    class Scene;
}

namespace Gorgon::ECS{

    class IScriptable;

    enum class ScriptStage{
        ACTIVE=0,
        FRAME,
        RENDER,
        DESTROYED
    };

    class ScriptPool{
        public:
        Gorgon::Gaming::Scene& scene;
        std::vector<std::unique_ptr<IScriptable>> dense;
        std::vector<uint32_t> sparse;
        std::vector<uint32_t> ownerIds;
        std::vector<std::pair<std::unique_ptr<IScriptable>,Entity>> pending;
        ScriptPool(Gorgon::Gaming::Scene& scene); 
        ~ScriptPool(); 

            template<class T>
            void Add(const Entity& e){
                if(Has(e)) return;
                auto data=std::make_unique<T>(scene,e);
                pending.push_back(std::make_pair(std::move(data),e));
            }
            template<class T>
            T* Get(const Entity& e){
                if(!Has(e)) return nullptr;
                size_t pairId=sparse[e.id];
                return static_cast<T*>(dense[pairId].get());
            }

            void Remove(const Entity& e);
            void RunStage(ScriptStage stage,unsigned int dt);

            bool Has(const Entity& e){
                if(e.id>=sparse.size()){return false;}
                uint32_t pairId=sparse[e.id];
                if(pairId==UINT32_MAX) return false;
                if(dense.size()<=pairId || ownerIds.size()<=pairId){return false;}
                return ownerIds[pairId]==e.id;
            }
            
            void Step();
    };
};