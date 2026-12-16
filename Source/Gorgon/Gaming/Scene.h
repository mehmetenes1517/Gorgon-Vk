#pragma once
#include<Gorgon/Scene.h>
#include<Gorgon/Gaming/Layer.h>
#include"ECS/World.h"
#include"AssetManager.h"
#include"InputManager.hpp"
#include"Components/Transform.h"
#include"Components/AnimationPlayer.h"
#include"Components/Sprite.h"
#include"Components/Camera2D.h"
namespace Gorgon{
    namespace Gaming{

    class Object;
    class Scene : public Gorgon::Scene
    {
        public:
        Scene(Gorgon::SceneID id = Gorgon::NoSceneID, bool mouseinput = true): Gorgon::Scene(id,mouseinput),world(*this){}
        Scene(Gorgon::SceneManager &parent, Gorgon::SceneID id = Gorgon::NoSceneID, bool mouseinput = true):Gorgon::Scene(parent,id,mouseinput),world(*this){}
        
        Gorgon::ECS::World& GetWorld(){return world;}
        
        virtual bool RequiresKeyInput() const override;
        virtual void Activate() override;
        virtual void KeyEvent(Gorgon::Input::Key, float) override;
        
        Object CreateSpriteObject(const Geometry::Pointf& position, const Geometry::Sizef& size ,const std::string& bitmapTag,const Geometry::Rectanglef& bitmaprect);
        Object CreateAnimatedObject(const Geometry::Pointf& position, const Geometry::Sizef& size ,const std::string& animationTag,bool loop);
        
        InputManager& GetInputManager(){return inputManager;}
        AssetManager& GetAssetManager(){return assetManager;}
        
        
        protected:
        /// Called only for the first time this scene is activated.
        /// Allocate your resources here.
        virtual void first_activation() override{ }
        
        /// Called after very activation. first_activation will be called
        /// before activate.
        virtual void activate() override {  }
        /// Called *before* deactivation
        virtual void deactivate() override{  }
        /// Scene should perform its frame based operations in this
        /// function
        virtual void doframe(unsigned int delta) override;
        
        /// This is called after doframe to perform rendering operation.
        /// It is possible to receive render without receiving doframe,
        /// thus they should not be co-dependent.
        virtual void render() override;
        
        
        virtual void activate_scene() override;
        virtual void deactivate_scene() override;
        
        InputManager inputManager;
        AssetManager assetManager;
        Gorgon::Gaming::Layer game;
        Gorgon::ECS::World world;
    };
    }
}