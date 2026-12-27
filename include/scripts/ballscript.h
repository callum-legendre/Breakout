#ifndef BALLSCRIPT_H
#define BALLSCRIPT_H

#include "script.h"
#include "vector2.h"

#include <vector>
#include <SDL3/SDL.h>

class BallScript : public Script
{
    public:
    BallScript(GameObject& parent, const GameObject& paddle); // TODO: investigate this, is there a way to decouple?
    void Update(float deltaTime) override;
    void OnCollision(ColliderComponent& thisCollider, ColliderComponent& otherCollider) override;
    void LateUpdate(float) override;
    Vector2 GetVelocity() const;
    void SetVelocity(Vector2 newVelocity);

    private:

    // -- update stuff --
    float mTimer = 0.0f;
    static constexpr int mSpeedIncreaseInterval = 5; // this is in seconds
    static constexpr float mBaseSpeed = 100.0f;
    float mSpeed = 1; // speed is a sclar multiplier for the just the y value of velocity
    Vector2 mVelocity; // velocity is a vector that is applied to the ball each frame
    bool mOnPaddle = true;
    const GameObject& mPaddleReference;

    // -- collision stuff --
    bool mCollisionHappened = false;
    SDL_FRect mPreviousRect;
};

#endif
