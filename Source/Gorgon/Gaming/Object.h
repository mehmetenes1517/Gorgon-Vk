#pragma once
#include"ECS/Entity.h"
#include"Scene.h"
#include<forward_list>
#include<iterator>
namespace Gorgon::Gaming{

    class Object
    {
        private:
        Gorgon::ECS::Entity e;
        Gorgon::Gaming::Scene* scene;
        std::string tag;
        bool isActive=true;
        public:
        
        void Destroy(){scene->GetWorld().RemoveEntity(e);}
        void SetActive(bool active){isActive=active;}
        void SetTag(const std::string& tag){this->tag=tag;}
        std::string GetTag() const{return tag;}
        
        Object(Gorgon::Gaming::Scene* scene,Gorgon::ECS::Entity e):e(e),scene(scene){
            if(!scene) throw std::runtime_error("Invalid scene reference to object!");
            if(!scene->GetWorld().Has(e)) throw std::runtime_error("Invalid entity to object!");
        }
        Object(Gorgon::Gaming::Scene* scene):scene(scene){
            if(!scene) throw std::runtime_error("Invalid scene reference to object!");
            e=scene->GetWorld().CreateEntity();
        }
        template<class T>
        void AddScript(){
            if(scene->GetWorld().GetScript<T>(e)!=nullptr) return;
            scene->GetWorld().AddScript<T>(e);
        }
        template<class T>
        T* GetScript(){
            return scene->GetWorld().GetScript<T>(e);
        }
        
        template<class T>
        T* GetComponent(){
            if(!scene->GetWorld().Has(e)) return nullptr;
            return scene->GetWorld().GetComponent<T>(e);
        }
        template<class T>
        bool HasComponent(){
            if(!scene->GetWorld().Has(e)) return false;
            for (auto& pool:scene->GetWorld().componentPools)
            {
                if(pool->Has(e)){
                    return true;
                }
            }
            return false;
        }
        template<class T>
        void AddComponent(const T& component){
            if(!scene->GetWorld().Has(e)) return;
            scene->GetWorld().AddComponent<T>(e,component);
        }
        template<class T>
        void AddComponent(T&& component){
            if(!scene->GetWorld().Has(e)) return;
            scene->GetWorld().AddComponent<T>(e,std::forward<T>(component));
        }
    };
    
};