#pragma once
#include<Gorgon/Geometry.h>
namespace Gorgon::Component{

    /// Position and size of an entity in the world.
    struct Transform{
        
        /// Top left corner.
        Gorgon::Geometry::Pointf position;
        /// Width and height.
        Gorgon::Geometry::Sizef size;
        
    };
};