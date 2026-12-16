#include"Scene.h"
#include"Object.h"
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
        game.Clear();
        world.Each<Gorgon::Component::Sprite,Gorgon::Component::Transform>([&](Gorgon::Component::Sprite& sprite,Gorgon::Component::Transform& transform){
            game.Draw(*sprite.bitmap,Gorgon::Geometry::Rectanglef(sprite.pivot,sprite.size),transform.position,transform.size);
        });
        world.Each<Gorgon::Component::AnimationPlayer,Gorgon::Component::Transform>([&](Gorgon::Component::AnimationPlayer& anim,Gorgon::Component::Transform& transform){
            if(anim.flip){
                Gorgon::Geometry::Pointf topright=Gorgon::Geometry::Pointf(transform.position.X+transform.size.Width,transform.position.Y);
                Gorgon::Geometry::Pointf bottomleft=Gorgon::Geometry::Pointf(transform.position.X,transform.position.Y+transform.size.Height);
                anim.anim.DrawStretched(game,Gorgon::Geometry::Rectanglef(topright,bottomleft));
            }else{
                anim.anim.DrawStretched(game,Gorgon::Geometry::Rectanglef(transform.position,transform.size));
            }
        });
        world.RunScriptStage(Gorgon::ECS::ScriptStage::RENDER);   
    }
    void Scene::doframe(unsigned int delta) {
        world.RunScriptStage(Gorgon::ECS::ScriptStage::FRAME,delta);
        world.Step(delta);   
        inputManager.Clear();  
        
        world.Each<Gorgon::Component::Camera,Gorgon::Component::Transform>([&](Gorgon::Component::Camera& camera,Gorgon::Component::Transform& transform){
            game.GetCamera()=Gorgon::Gaming::Camera{
                Gorgon::Geometry::Pointf(transform.position.X+transform.size.Width/2,transform.position.Y+transform.size.Height/2),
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
    
    
    Object Scene::CreateSpriteObject(const Gorgon::Component::Transform& t,const Gorgon::Component::Sprite& s){
        Object obj(this);
        obj.AddComponent<Gorgon::Component::Transform>(t);
        obj.AddComponent<Gorgon::Component::Sprite>(s);
        return obj;
    }
    Object Scene::CreateAnimatedObject(const Gorgon::Component::Transform& t,Gorgon::Component::AnimationPlayer&& a){
        Object obj(this);
        obj.AddComponent<Gorgon::Component::Transform>(t);
        obj.AddComponent<Gorgon::Component::AnimationPlayer>(std::forward<Gorgon::Component::AnimationPlayer>(a));
        return obj;
    }
    
};