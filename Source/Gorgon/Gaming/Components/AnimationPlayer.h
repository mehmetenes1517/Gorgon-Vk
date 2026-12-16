#pragma once
#include<Gorgon/Graphics/TextureAnimation.h>
#include<Gorgon/Animation/Instance.h>
#include<Gorgon/Animation.h>
#include<memory>
#pragma once
#include <memory>
#include <utility>
#include <Gorgon/Animation.h>
#include <Gorgon/Graphics/Animations.h>

namespace Gorgon::Component{

struct AnimationPlayer {
    
    std::unique_ptr<Gorgon::Animation::Controller> controller;
    Gorgon::Graphics::Instance                     anim;
    
    bool wasfinished = false;  
    bool flip = false;  
    
    public:
    AnimationPlayer() = default;
    AnimationPlayer(const Gorgon::Graphics::RectangularAnimationProvider &prov,
        Gorgon::Animation::Governor &governor, bool loop = true)
        : controller(std::make_unique<Gorgon::Animation::Controller>()) {
            controller->SetGovernor(governor);
            SetClip(prov, loop);
        }
        AnimationPlayer(AnimationPlayer &&) = default;
        AnimationPlayer &operator=(AnimationPlayer &&other) {
            if(this != &other) {
                anim        = std::move(other.anim);
                controller  = std::move(other.controller);
                wasfinished = other.wasfinished;
            }
            return *this;
        }
        AnimationPlayer(const AnimationPlayer &) = delete;
        AnimationPlayer &operator=(const AnimationPlayer &) = delete;
        /// Changes the clip 
        void SetClip(const Gorgon::Graphics::RectangularAnimationProvider &prov, bool loop = true) {
            anim.RemoveAnimation();
            anim = Gorgon::Graphics::Instance(prov.CreateAnimation(*controller));
            controller->Reset();
            controller->SetLength(unsigned(std::max(0, anim->GetDuration())));
            if(loop) controller->Loop(); else controller->Play();
            wasfinished = false;
        }
        bool IsValid() const { return controller && anim.HasAnimation(); }
        bool isFinished() const{return wasfinished;}
        bool isFlipped() const{return flip;}
        void SetFlipped(bool flip){this->flip=flip;}
    };
};