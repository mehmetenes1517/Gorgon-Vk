#pragma once
#include"../Object.h"
namespace Gorgon::ECS{

    class IScriptable{
    protected:
        Gorgon::Gaming::Object object; 
        Gorgon::Gaming::Scene& scene;
    public:
        IScriptable(Gorgon::Gaming::Scene& scene,Entity e);
        virtual ~IScriptable()=default;

        virtual void active(){}
        virtual void frame(unsigned int dt){}
        virtual void render(){}
        virtual void destroyed(){}
    };
};