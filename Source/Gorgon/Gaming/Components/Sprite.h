#pragma once
#include<Gorgon/Graphics/Bitmap.h>
#include<Gorgon/Geometry.h>
namespace Gorgon::Component{
    struct Sprite{
        Gorgon::Graphics::Bitmap* bitmap;
        Gorgon::Geometry::Pointf pivot;
        Gorgon::Geometry::Sizef size;
    };
};