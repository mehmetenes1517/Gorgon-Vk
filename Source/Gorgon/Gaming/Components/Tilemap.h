#pragma once
#include<vector>
#include<iostream>
#include<cstdint>
#include<Gorgon/Geometry.h>
namespace Gorgon::Component{
    struct Tilemap{
        std::vector<std::string> tileTypes;
        std::vector<uint32_t> tiles;
        Gorgon::Geometry::Pointf tileSize;
        uint32_t w,h;

    };
}