#include"Scene.h"
#include"Object.h"
#include<Gorgon/Scene/SceneManager.h>
#include"Components/Transform.h"
#include"Components/AnimationPlayer.h"
#include"Components/Sprite.h"
#include"Components/Camera2D.h"
#include"Components/Tilemap.h"
namespace Gorgon::Gaming{

    Scene::Scene(Gorgon::SceneID id, bool mouseinput): 
        Gorgon::SceneBase(id),
        Shortcuts(*this),
        ui(uilayer),
        world(*this)
    {
        ui.SetFocusStrategy(UI::WidgetContainer::Strict);
        main.Add(graphics);
        graphics.Add(game);
        if(mouseinput) main.Add(mouse);
        main.Add(uilayer);
    }
    Scene::Scene(Gorgon::SceneManager &parent, Gorgon::SceneID id, bool mouseinput): 
        Scene(id,mouseinput)
    {
        this->parent=&parent;
    }
    
    void Scene::on_activate() {
        parent->SetFocusStrategy(ui.GetFocusStrategy());
        ui.BoundsChanged();
    }
    void Scene::on_deactivate() {
        ui.RemoveFocus();
    }
    void Scene::on_resized(const Geometry::Size &newsize) {
        ui.BoundsChanged();
    }
    bool Scene::key_preview(Gorgon::Input::Key key, float pressed) {
        return ui.KeyPressed(key,pressed);
    }
    bool Scene::char_preview(Char c) {
        return ui.CharacterPressed(c);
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
        //tilemaps are drawn first to stay in the background
        world.Each<Transform,Tilemap>([&](Transform& transform,Tilemap& tilemap){
            for (size_t i = 0; i < tilemap.h; i++)
            {
                for (size_t j = 0; j < tilemap.w; j++){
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
            //swapping left and right edges mirrors the animation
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
        //pressed and released states are valid only for a single frame
        inputManager.Clear();  
        
        //if there are multiple cameras, the last one is used
        world.Each<Camera2D ,Transform>([&](Camera2D& camera,Transform& transform){
            game.GetCamera()=Gorgon::Gaming::Camera{
                Pointf(transform.position.X+transform.size.Width/2,transform.position.Y+transform.size.Height/2),
                camera.offset,
                camera.zoom,
                camera.rotation
            };
        });
    }
    
    void Scene::keyevent(Gorgon::Input::Key key, float pressed) { 
        //escape closes the application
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