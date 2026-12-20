#pragma once
#include<vector>
#include<iostream>
#include<cstdint>
#include<Gorgon/Geometry.h>
namespace Gorgon::Component{
    /// Grid of tiles, drawn starting from the position of the Transform.
    struct Tilemap{
        /// Bitmap tags of the tile types.
        std::vector<std::string> tileTypes;
        /// Indices into tileTypes, stored row by row (w*h elements).
        std::vector<uint32_t> tiles;
        /// Size of a tile. Not used yet, tiles are drawn in their bitmap size.
        Gorgon::Geometry::Pointf tileSize;
        /// Number of columns and rows.
        uint32_t w,h;

    };
}