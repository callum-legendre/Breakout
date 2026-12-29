#include "scripts/paddlescript.h"
#include "gameObject.h"
#include "vector2.h"
#include "playerInput.h"
#include "components/colliderComponent.h"
#include "scripts/ballscript.h"
#include "scripts/brickscript.h"

#include <SDL3/SDL.h>
#include <algorithm>

PaddleScript::PaddleScript(GameObject& parent) : Script(parent) {}

void PaddleScript::Update(float)
{
    SDL_FRect paddleTransform = mParent.GetTransform();

    Vector2 centerPaddle = Vector2(mInput.mousePos.x - (paddleTransform.w / 2), paddleTransform.y);

    mParent.SetPosition(centerPaddle);
}

void PaddleScript::OnCollision(ColliderComponent& thisCollider, ColliderComponent& otherCollider)
{
    if (otherCollider.GetParent().HasScript<BallScript>()){

        BallScript& ballScript = otherCollider.GetParent().GetScript<BallScript>();

        SDL_FRect paddleTransform = thisCollider.GetColliderRect();
        Vector2 centerPaddle = Vector2(paddleTransform.x + (paddleTransform.w / 2), paddleTransform.y + (paddleTransform.h / 2));

        SDL_FRect ballTransform = otherCollider.GetColliderRect();
        Vector2 centerBall = Vector2(ballTransform.x + (ballTransform.w / 2), ballTransform.y + (ballTransform.h / 2));

        float offset = (centerBall.x - centerPaddle.x) / (paddleTransform.w / 2.0f);

        offset = std::clamp(offset, -1.0f, 1.0f);

        Vector2 ballVelocity = ballScript.GetVelocity();
        ballVelocity.x = offset;

        ballScript.SetVelocity(ballVelocity);
    }
}
