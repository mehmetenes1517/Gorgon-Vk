#pragma once

#include<unordered_map>
#include<cstdint>
#include<Gorgon/Graphics/TextureAnimation.h>
#include<Gorgon/Graphics/Bitmap.h>

namespace Gorgon::Gaming{

        /// Loads and stores the assets of a scene, assets are accessed using their tags.
        class AssetManager{
        protected:
            /// Loaded bitmaps by tag.
            std::unordered_map<std::string,Gorgon::Graphics::Bitmap> bitmaps; 
            /// Loaded animations by tag.
            std::unordered_map<std::string,Gorgon::Graphics::BitmapAnimationProvider> animations; 
        public:
            /// Loads a bitmap from a file.
            void LoadBitmap(const std::string& tag,const std::string& filename){
                auto& b=bitmaps[tag];
                b.Import(filename);
                b.Prepare();
            }
            /// Creates a bitmap from a tile of a loaded atlas.
            void LoadBitmap(const std::string& tag,const std::string& BitmapAtlasTag,const Gorgon::Geometry::Sizef& tileSize,uint32_t row,uint32_t column){
                auto& atlasImage=bitmaps[BitmapAtlasTag];
                Gorgon::Graphics::Bitmap bmap=atlasImage.Slice(Geometry::Bounds(
                    Geometry::Point(column*tileSize.Width,row*tileSize.Height),
                    Geometry::Size(tileSize.Width,tileSize.Height)
                ));
                bmap.Prepare();
                bitmaps[tag]=std::move(bmap);
                
            }
            /// Creates an animation from a row of a loaded atlas. columnEnd is excluded,
            /// milliseconds is the duration of a frame.
            void LoadAnimation(const std::string& animTag,const std::string& BitmapAtlasTag,const Gorgon::Geometry::Sizef& frameSize,uint32_t row,uint32_t columnStart,uint32_t columnEnd,uint32_t milliseconds){
                LoadAnimation(animTag,bitmaps[BitmapAtlasTag],frameSize,row,columnStart,columnEnd,milliseconds);
            }
            /// Creates an animation from a row of the given atlas. columnEnd is excluded,
            /// milliseconds is the duration of a frame.
            void LoadAnimation(const std::string& animTag,Gorgon::Graphics::Bitmap& BitmapAtlas,const Gorgon::Geometry::Sizef& frameSize,uint32_t row,uint32_t columnStart,uint32_t columnEnd,uint32_t milliseconds){
                uint32_t width=BitmapAtlas.CalculateSize().Width;
                uint32_t height=BitmapAtlas.CalculateSize().Height;

                Gorgon::Graphics::BitmapAnimationProvider bitmapAnimProvider;
                for (size_t x = columnStart; x < columnEnd; x++)
                {
                    if(uint32_t(x*frameSize.Width)>width || uint32_t(row*frameSize.Height)>height) break;
                    Gorgon::Graphics::Bitmap bmap=BitmapAtlas.Slice(Gorgon::Geometry::Bounds(Gorgon::Geometry::Pointf(x*frameSize.Width,row*frameSize.Height),Gorgon::Geometry::Size(frameSize.Width,frameSize.Height)));
                    bmap.Prepare();
                    bitmapAnimProvider.Add(std::move(bmap),milliseconds);
                }
                bitmapAnimProvider.Prepare();
                animations[animTag]=std::move(bitmapAnimProvider);
            }
            /// Returns the animation with the given tag or nullptr.
            Gorgon::Graphics::BitmapAnimationProvider* Animation(const std::string& tag){
                for(auto& [key ,val]: animations){
                    if(key==tag) return &animations[tag];
                }
                return nullptr;
            }
            /// Returns the bitmap with the given tag or nullptr.
            Gorgon::Graphics::Bitmap* Bitmap(const std::string& tag){
                for(auto& [key ,val]: bitmaps){
                    if(key==tag) return &bitmaps[tag];
                }
                return nullptr;
            }

    };
};
