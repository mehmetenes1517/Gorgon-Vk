#pragma once

#include<Gorgon/Geometry.h> 
namespace Gorgon::Component{
    struct Camera{
        Gorgon::Geometry::Pointf offset={0.0f,0.0f};
        float zoom=1;
        float rotation=0;
        //Smooth Follow Camera TODO
        
    };
};