#include"IScriptable.h"
namespace Gorgon::ECS{

    IScriptable::IScriptable(Gorgon::Gaming::Scene& scene,Gorgon::ECS::Entity e):object(&scene,e),scene(scene){}
};