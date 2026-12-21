#pragma once

#include<unordered_map>
#include<cstdint>
#include<memory>
#include<Gorgon/Graphics/TextureAnimation.h>
#include<Gorgon/Graphics/Bitmap.h>

namespace Gorgon::Gaming{

        /// Loads and stores the assets of a scene, assets are accessed using their tags.
        class AssetManager {
        protected:
            /// all visual assets (bitmaps and animations)
            std::unordered_map<std::string, std::unique_ptr<Gorgon::Graphics::RectangularAnimationProvider>> images;

            /// Returns the asset with the given tag as a bitmap, or nullptr if it is missing or not a bitmap.
            Gorgon::Graphics::Bitmap *atlas(const std::string &tag) {
                return Get<Gorgon::Graphics::Bitmap>(tag);
            }

        public:
            /// Loads a bitmap from a file.
            void LoadBitmap(const std::string &tag, const std::string &filename) {
                auto b = std::make_unique<Gorgon::Graphics::Bitmap>();
                b->Import(filename);
                b->Prepare();
                images[tag] = std::move(b);
            }

            /// Creates a bitmap from a tile of a loaded atlas.
            void LoadBitmap(const std::string &tag, const std::string &atlasTag,
                            const Gorgon::Geometry::Sizef &tileSize, uint32_t row, uint32_t column) {
                auto *src = atlas(atlasTag);
                if(!src) return;

                auto b = std::make_unique<Gorgon::Graphics::Bitmap>(src->Slice(Gorgon::Geometry::Bounds(
                    Gorgon::Geometry::Point(column * tileSize.Width, row * tileSize.Height),
                    Gorgon::Geometry::Size(tileSize.Width, tileSize.Height)
                )));
                b->Prepare();
                images[tag] = std::move(b);
            }

            /// Creates an animation from a row of a loaded atlas. columnEnd is excluded,
            /// milliseconds is the duration of a frame.
            void LoadAnimation(const std::string &animTag, const std::string &atlasTag,
                            const Gorgon::Geometry::Sizef &frameSize, uint32_t row,
                            uint32_t columnStart, uint32_t columnEnd, uint32_t milliseconds) {
                if(auto *src = atlas(atlasTag))
                    LoadAnimation(animTag, *src, frameSize, row, columnStart, columnEnd, milliseconds);
            }

            /// Creates an animation from a row of the given atlas. columnEnd is excluded,
            /// milliseconds is the duration of a frame.
            void LoadAnimation(const std::string &animTag, Gorgon::Graphics::Bitmap &atlas,
                            const Gorgon::Geometry::Sizef &frameSize, uint32_t row,
                            uint32_t columnStart, uint32_t columnEnd, uint32_t milliseconds) {
                auto size = atlas.GetSize();
                auto anim = std::make_unique<Gorgon::Graphics::BitmapAnimationProvider>();

                for(uint32_t x = columnStart; x < columnEnd; x++) {
                    // frame'in tamamı atlasın içinde olmalı
                    if((x + 1) * frameSize.Width > size.Width || (row + 1) * frameSize.Height > size.Height)
                        break;

                    Gorgon::Graphics::Bitmap frame = atlas.Slice(Gorgon::Geometry::Bounds(
                        Gorgon::Geometry::Point(x * frameSize.Width, row * frameSize.Height),
                        Gorgon::Geometry::Size(frameSize.Width, frameSize.Height)
                    ));
                    frame.Prepare();
                    anim->Add(std::move(frame), milliseconds);
                }

                anim->Prepare();
                images[animTag] = std::move(anim);
            }

            /// Returns the asset with the given tag, or nullptr.
            Gorgon::Graphics::RectangularAnimationProvider *Get(const std::string &tag) {
                auto it = images.find(tag);
                return it != images.end() ? it->second.get() : nullptr;
            }

            /// Returns the asset with the given tag as T, or nullptr if it is missing or of another type.
            template<class T>
            T *Get(const std::string &tag) {
                return dynamic_cast<T *>(Get(tag));
            }
        };
};
