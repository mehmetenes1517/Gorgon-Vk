#pragma once

#include<unordered_map>
#include<cstdint>
#include<Gorgon/Graphics/TextureAnimation.h>
#include<Gorgon/Graphics/Bitmap.h>

namespace Gorgon::Gaming{

        class AssetManager{
        protected:
            std::unordered_map<std::string,Gorgon::Graphics::Bitmap> bitmaps; 
            std::unordered_map<std::string,Gorgon::Graphics::BitmapAnimationProvider> animations; 
        public:
            void LoadBitmap(const std::string& tag,const std::string& filename){
                auto& b=bitmaps[tag];
                b.Import(filename);
                b.Prepare();
            }
            void LoadBitmap(const std::string& tag,const std::string& BitmapAtlasTag,const Gorgon::Geometry::Sizef& tileSize,uint32_t row,uint32_t column){
                auto& atlasImage=bitmaps[BitmapAtlasTag];
                Gorgon::Graphics::Bitmap bmap=atlasImage.Slice(Geometry::Bounds(
                    Geometry::Point(column*tileSize.Width,row*tileSize.Height),
                    Geometry::Size(tileSize.Width,tileSize.Height)
                ));
                bmap.Prepare();
                bitmaps[tag]=std::move(bmap);
                
            }
            void LoadAnimation(const std::string& animTag,const std::string& BitmapAtlasTag,const Gorgon::Geometry::Sizef& frameSize,uint32_t row,uint32_t columnStart,uint32_t columnEnd,uint32_t milliseconds){
                LoadAnimation(animTag,bitmaps[BitmapAtlasTag],frameSize,row,columnStart,columnEnd,milliseconds);
            }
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
                    std::cout<<"a";
                }
                bitmapAnimProvider.Prepare();
                animations[animTag]=std::move(bitmapAnimProvider);
            }
            Gorgon::Graphics::BitmapAnimationProvider* Animation(const std::string& tag){
                for(auto& [key ,val]: animations){
                    if(key==tag) return &animations[tag];
                }
                return nullptr;
            }
            Gorgon::Graphics::Bitmap* Bitmap(const std::string& tag){
                for(auto& [key ,val]: bitmaps){
                    if(key==tag) return &bitmaps[tag];
                }
                return nullptr;
            }

    };
};
