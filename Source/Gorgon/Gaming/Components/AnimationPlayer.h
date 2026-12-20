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

/// Plays an animation clip at the Transform of the entity.
struct AnimationPlayer {
    
    /// Controls the timing of the animation. Kept on the heap so its address is stable.
    std::unique_ptr<Gorgon::Animation::Controller> controller;
    /// Animation instance that is drawn.
    Gorgon::Graphics::Instance                     anim;
    
    /// Whether the clip is finished. Not updated yet, always false.
    bool wasfinished = false;  
    /// Whether the animation is drawn mirrored.
    bool flip = false;  
    
    public:
    /// Creates an empty player, set a clip before using it.
    AnimationPlayer() = default;
    /// Creates a player that starts playing the given clip. Governor is generally the scene.
    AnimationPlayer(const Gorgon::Graphics::RectangularAnimationProvider &prov,
        Gorgon::Animation::Governor &governor, bool loop = true)
        : controller(std::make_unique<Gorgon::Animation::Controller>()) {
            controller->SetGovernor(governor);
            SetClip(prov, loop);
        }
        /// Players can be moved but not copied.
        AnimationPlayer(AnimationPlayer &&) = default;
        AnimationPlayer &operator=(AnimationPlayer &&other) {
            if(this != &other) {
                anim        = std::move(other.anim);
                controller  = std::move(other.controller);
                wasfinished = other.wasfinished;
                flip=other.flip;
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
        /// Returns whether there is a clip to play.
        bool IsValid() const { return controller && anim.HasAnimation(); }
        /// Returns whether the clip is finished. Not implemented yet, always returns false.
        bool isFinished() const{return wasfinished;}
        /// Returns whether the animation is drawn mirrored.
        bool isFlipped() const{return flip;}
        /// Sets whether the animation is drawn mirrored.
        void SetFlipped(bool flip){this->flip=flip;}
    };
};