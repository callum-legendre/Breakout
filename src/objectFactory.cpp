#include "objectFactory.h"

#include "components/colliderComponent.h"
#include "components/inputComponent.h"
#include "components/spriteComponent.h"
#include "scripts/ballscript.h"
#include "scripts/brickscript.h"
#include "scripts/paddlescript.h"

#include "gameObject.h"
#include "resourceManager.h"

ObjectFactory::ObjectFactory(const ResourceManager& resourceManager) : mResourceManager(resourceManager) {}

std::unique_ptr<GameObject> ObjectFactory::CreateBall(const GameObject& paddle) const
{
    SpriteInfo ballInfo = mResourceManager.GetTexture(BALL);

    SDL_FRect paddleRect = paddle.GetTransform();
    SDL_FRect ballTransform = {paddleRect.x + paddleRect.w / 2, paddleRect.y - ballInfo.spriteHeight, ballInfo.spriteWidth, ballInfo.spriteHeight};
    std::unique_ptr<GameObject> ball = std::make_unique<GameObject>(ballTransform);

    ball->AddComponent<ColliderComponent>(*ball);

    ball->AddComponent<SpriteComponent>(*ball, ballInfo);

    ball->AddComponent<InputComponent>(*ball);

    ball->AddScript<BallScript>(*ball, paddle);

    return ball;
}

std::unique_ptr<GameObject> ObjectFactory::CreatePaddle() const
{
    SpriteInfo paddleInfo = mResourceManager.GetTexture(PADDLE);

    SDL_FRect paddleTransform = {320, 470, paddleInfo.spriteWidth, paddleInfo.spriteHeight}; // dimensions of the paddle are 86x10, location does not matter because it will soon be overwritten by input
    std::unique_ptr<GameObject> paddle = std::make_unique<GameObject>(paddleTransform); 

    paddle->AddComponent<ColliderComponent>(*paddle);
    paddle->AddComponent<InputComponent>(*paddle);
    paddle->AddComponent<SpriteComponent>(*paddle, paddleInfo);

    paddle->AddScript<PaddleScript>(*paddle);

    return paddle;
}

std::unique_ptr<GameObject> ObjectFactory::CreateBrick(int brickHealth, float x, float y) const
{
    SpriteInfo brickInfo = mResourceManager.GetTexture(BRICK);

    SDL_FRect brickTransform = {x, y, brickInfo.spriteWidth, brickInfo.spriteHeight}; // bricks always are 32x32, positions decided before function call
    std::unique_ptr<GameObject> brick = std::make_unique<GameObject>(brickTransform); 

    brick->AddComponent<ColliderComponent>(*brick);
    brick->AddScript<BrickScript>(*brick, brickHealth);


    brick->AddComponent<SpriteComponent>(*brick, brickInfo);
    brick->GetComponent<SpriteComponent>().ChangeFrame(brickHealth-1);

    return brick;
}

std::unique_ptr<GameObject> ObjectFactory::CreateWall(SDL_FRect transform) const
{
    const SpriteInfo wallInfo = mResourceManager.GetTexture(WALL);

    std::unique_ptr<GameObject> wall = std::make_unique<GameObject>(transform);

    wall->AddComponent<ColliderComponent>(*wall);
    wall->AddComponent<SpriteComponent>(*wall, wallInfo);

   return wall;
}