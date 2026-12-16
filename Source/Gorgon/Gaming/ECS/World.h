#pragma once
#include"EntityAllocator.h"
#include"ScriptPool.h"
#include"Pool.h"
#include<memory>
#include<tuple>
#include<iostream>
#include<climits>
#include<type_traits>


namespace Gorgon::ECS{

    /// @brief this is for managing pool types with indices
    inline size_t __counter__=0;
    template<class T>
    size_t TypeId(){
        static size_t typeIndex=__counter__++;
        return typeIndex;
    }   



    /// @brief low level ecs class that manages entities and component pools 
    class World{
        public:
            EntityAllocator entityAllocator;
            std::vector<std::unique_ptr<IPool>> componentPools;
            ScriptPool scriptPool;
            std::vector<Entity> toDestroy;
            
            World(Gorgon::Gaming::Scene& scene):scriptPool(scene){}
            Entity CreateEntity();
            void RemoveEntity(const Entity& e);
            void FlushEntities();


            template<class T>
            void AddScript(const Entity& e){
                if(scriptPool.Has(e)) return;
                scriptPool.Add<T>(e);
            }
            template<class T>
            T* GetScript(const Entity& e){
                if(!scriptPool.Has(e)) return nullptr;
                return static_cast<T*>(scriptPool.Get<T>(e));
            }
            //Component Mechanics
            template<class T>
            void RegisterPool(){
                auto pool=std::make_unique<Pool<T>>();
                TypeId<Pool<T>>();
                componentPools.push_back(std::move(pool));
            }
            
            template<class T>
            Pool<T>* GetPool(){
                size_t id=TypeId<Pool<T>>();
                if(id>=componentPools.size()) return nullptr;
                return static_cast<Pool<T>*>(componentPools[id].get());
            } 

            template<class T>
            void AddComponent(const Entity& e,const T& component){
                if(!entityAllocator.isValid(e)){
                    std::cerr<<"\nInvalid Entity : "<<e.id;
                    return;
                }
                //check whether our pool has T type of IPool or not here 
                if(!GetPool<T>()){
                    RegisterPool<T>();
                }
                //lets assume we have it for now
                Pool<T>* pool=GetPool<T>();
                if(!pool) return;
                pool->Add(e,component);
            }
            template<class T>
            void AddComponent(const Entity& e,T&& component){
                if(!entityAllocator.isValid(e)){
                    std::cerr<<"\nInvalid Entity : "<<e.id;
                    return;
                }
                //check whether our pool has T type of IPool or not here 
                if(!GetPool<T>()){
                    RegisterPool<T>();
                }
                //lets assume we have it for now
                Pool<T>* pool=GetPool<T>();
                if(!pool) return;
                pool->Add(e,std::forward<T>(component));
            }

            template<class T> 
            T* GetComponent(const Entity& e){
                Pool<T>* pool=GetPool<T>();
                if(!pool) return nullptr;
                if(!pool->Has(e)) return nullptr;
                return pool->Get(e);
            }
            
            bool Has(const Entity& e);
            void RunScriptStage(ScriptStage stage=ScriptStage::ACTIVE,unsigned int dt=0);

            template<class... Ts, class F>
            void Each(F&& f) {
                static_assert(sizeof...(Ts) > 0, "each en az bir bileşen ister");

                auto pools = std::make_tuple(GetPool<std::remove_cv_t<Ts>>()...);

                if (std::apply([](auto*... p) { return ((p == nullptr) || ...); }, pools))
                    return;

                const std::vector<uint32_t>* lead = nullptr;
                size_t best = SIZE_MAX;
                std::apply([&](auto*... p) {
                    ((p->size() < best ? (best = p->size(), lead = &p->ownerIds) : lead), ...);
                }, pools);

                std::vector<uint32_t> list = *lead;

                for (uint32_t id : list) {
                    Entity e{id,0}; 

                    if (!std::apply([&](auto*... p) { return (p->Has(e) && ...); }, pools))
                        continue;

                    std::apply([&](auto*... p) {
                        if constexpr (std::is_invocable_v<F&, const Entity&, Ts&...>)
                            f(e, p->dense[p->sparse[id]]...);
                        else
                            f(p->dense[p->sparse[id]]...);
                    }, pools);
                }
            }
            void Step(unsigned int delta);
    };
};