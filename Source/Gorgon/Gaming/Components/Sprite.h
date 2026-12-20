#pragma once
#include<Gorgon/Graphics/Bitmap.h>
#include<Gorgon/Geometry.h>
namespace Gorgon::Component{
    /// Draws a region of a bitmap at the Transform of the entity.
    struct Sprite{
        /// Bitmap to draw, not owned by the sprite.
        Gorgon::Graphics::Bitmap* bitmap;
        /// Top left corner of the region in the bitmap.
        Gorgon::Geometry::Pointf pivot;
        /// Size of the region in the bitmap.
        Gorgon::Geometry::Sizef size;
    };
};