#include"Scene.h"
#include"Object.h"
#include"Components/Transform.h"
#include"Components/AnimationPlayer.h"
#include"Components/Sprite.h"
#include"Components/Camera2D.h"
#include"Components/Tilemap.h"
namespace Gorgon::Gaming{

    void Scene::activate_scene() {
        if(isactive) return;
        if(!parent)
        throw std::runtime_error("This scene has no parent");
        parent->Add(main);
        main.Add(graphics);
        graphics.Add(game);
        
        parent->Add(ui);
        ui.Resize(Gorgon::UI::Pixels(parent->GetInteriorSize()));
        
        Gorgon::Animation::Governor::Activate();
        isactive = true;
        if(first) {
            first = false;
            first_activation();
        }
        
        activate();
        ActivatedEvent();
    }
    void Scene::deactivate_scene() {
        if(!isactive) return;
        deactivate();
        if(main.HasParent())
        main.GetParent().Remove(main);
        
        ui.Remove();
        
        Gorgon::Animation::Governor::Default().Activate();
        isactive = false;
        DeactivatedEvent();
    }
    
    void Scene::Activate() {
        if(parent)
        parent->SwitchScene(id);
    }
    
    void Scene::render(){
        using Gorgon::Component::Transform;
        using Gorgon::Component::Camera2D;
        using Gorgon::Component::Sprite;
        using Gorgon::Component::Tilemap;
        using Gorgon::Component::AnimationPlayer;
        using Gorgon::Geometry::Rectanglef;
        using Gorgon::Geometry::Pointf;
        using Gorgon::ECS::ScriptStage;

        game.Clear();
        world.Each<Transform,Tilemap>([&](Transform& transform,Tilemap& tilemap){
            for (size_t i = 0; i < tilemap.h; i++)
            {
                for (size_t j = 0; j < tilemap.h; j++){
                    std::string type=tilemap.tileTypes[tilemap.tiles[i*tilemap.w+j]];
                    auto* bitmap=assetManager.Bitmap(type);
                    bitmap->DrawStretched(game,Gorgon::Geometry::Rectanglef(Pointf(transform.position.X+ j*bitmap->GetWidth(),transform.position.Y+i*bitmap->GetHeight()),bitmap->GetSize()));
                }
            }
            
        });
        world.Each<Sprite , Transform>([&](Sprite& sprite,Transform& transform){
            game.Draw(*sprite.bitmap,Rectanglef(sprite.pivot,sprite.size),transform.position,transform.size);
        });


        world.Each<AnimationPlayer ,Transform>([&](AnimationPlayer& anim,Transform& transform){
            if(anim.flip){
                Pointf topright=Pointf(transform.position.X+transform.size.Width,transform.position.Y);
                Pointf bottomleft=Pointf(transform.position.X,transform.position.Y+transform.size.Height);
                anim.anim.DrawStretched(game,Rectanglef(topright,bottomleft));
            }else{
                anim.anim.DrawStretched(game,Rectanglef(transform.position,transform.size));
            }
        });
        world.RunScriptStage(ECS::ScriptStage::RENDER);   
    }
    void Scene::doframe(unsigned int delta) {

        using Gorgon::Component::Camera2D;
        using Gorgon::Component::Transform;
        using Gorgon::Geometry::Rectanglef;
        using Gorgon::Geometry::Pointf;
        using Gorgon::ECS::ScriptStage;

        world.RunScriptStage(ScriptStage::FRAME,delta);
        world.Step(delta);   
        inputManager.Clear();  
        
        world.Each<Camera2D ,Transform>([&](Camera2D& camera,Transform& transform){
            game.GetCamera()=Gorgon::Gaming::Camera{
                Pointf(transform.position.X+transform.size.Width/2,transform.position.Y+transform.size.Height/2),
                camera.offset,
                camera.zoom,
                camera.rotation
            };
        });
    }
    
    void Scene::KeyEvent(Gorgon::Input::Key key, float pressed) { 
        if(key==Gorgon::Input::Keyboard::Keycodes::Escape && pressed) exit(0);
        inputManager.DetectKeys(key,pressed);
    }
    
    bool Scene::RequiresKeyInput() const {return true;}
    
    Object Scene::CreateSpriteObject(const Geometry::Pointf& position, const Geometry::Sizef& size ,const std::string& bitmapTag,const Geometry::Rectanglef& bitmaprect){
        using Gorgon::Component::Transform;
        using Gorgon::Component::Sprite;
        
        Graphics::Bitmap* bmap=assetManager.Bitmap(bitmapTag);

        Object obj(this);
        obj.AddComponent<Component::Transform>(Transform{position,size});
        obj.AddComponent<Component::Sprite>(Sprite{bmap,Geometry::Pointf(0.0f,0.0f),Geometry::Sizef(bmap->GetWidth(),bmap->GetHeight())});
        return obj;
    }
    Object Scene::CreateAnimatedObject(const Geometry::Pointf& position, const Geometry::Sizef& size ,const std::string& animationTag,bool loop=true){
        using Gorgon::Component::Transform;
        using Gorgon::Component::AnimationPlayer;
        
        auto* anim=assetManager.Animation(animationTag);

        Object obj(this);
        obj.AddComponent<Component::Transform>(Transform{position,size});
        obj.AddComponent<Component::AnimationPlayer>(AnimationPlayer{*anim,*this,loop});
        return obj;
    }
    
};