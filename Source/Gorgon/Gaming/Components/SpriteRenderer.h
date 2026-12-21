#pragma once
#include"../../Graphics/Bitmap.h"
#include"ComponentBase.h"
namespace Gorgon::Component{

    struct SpriteRenderer : public ComponentBase {
        using ComponentBase::ComponentBase;
        
        
        // kopyalama yasak: iki nesne aynı animasyonu silmesin
        SpriteRenderer(const SpriteRenderer &) = delete;
        SpriteRenderer &operator=(const SpriteRenderer &) = delete;
        
        SpriteRenderer(SpriteRenderer &&o) noexcept
        : ComponentBase(std::move(o)),
        drawable(o.drawable), size(o.size), tint(o.tint),
        flip(o.flip), isVisible(o.isVisible) {
            o.drawable = nullptr;
        }
        SpriteRenderer &operator=(SpriteRenderer &&o) noexcept {
            if(this != &o) {
                release();
                ComponentBase::operator=(std::move(o));
                drawable = o.drawable; size = o.size; tint = o.tint;
                flip = o.flip; isVisible = o.isVisible;
                o.drawable = nullptr;
            }
            return *this;
        }
        ~SpriteRenderer(){release();}
        void SetFlip(bool flip){this->flip=flip;}
        bool Flip() const{return flip;}
        bool Visible() const {return isVisible;}
        void SetVisible(bool visible){isVisible=visible;}
        Gorgon::Geometry::Sizef Size() const{return size;}
        Gorgon::Geometry::Sizef& Size() {return size;}
        void SetSize(const Gorgon::Geometry::Sizef& size) {this->size=size;}
        Gorgon::Graphics::RectangularAnimation* Drawable() const{return drawable;}
        Gorgon::Graphics::RGBAf& Tint(){return tint;}
        void SetTint(Gorgon::Graphics::RGBAf t){tint=t;}
        
        void SetDrawable(const std::string &spriteTag) {
            release();
            if(auto *sprite = owner().GetScene()->GetAssetManager().Get(spriteTag)) {
                drawable = &sprite->CreateAnimation(true);
                size = sprite->GetSize();
            }
        }
        void SetDrawable(const std::string &spriteTag, Gorgon::Animation::ControllerBase &ctrl) {
            release();
            if(auto *p = owner().GetScene()->GetAssetManager().Get(spriteTag)) {
                drawable = &p->CreateAnimation(ctrl);   
                size = p->GetSize();
            }
        }
        void ClearDrawable() { release(); }
        private:
        void release() {
            if(drawable) drawable->DeleteAnimation();
            drawable = nullptr;
        }
        
        Gorgon::Graphics::RectangularAnimation *drawable = nullptr;
        Gorgon::Geometry::Sizef size{0.f, 0.f};
        Gorgon::Graphics::RGBAf tint = 1.f;
        bool flip = false;
        bool isVisible = true;
    };
};