#ifndef OBJECTFACTORY_H
#define OBJECTFACTORY_H

#include <memory>

class GameObject;
class ResourceManager;
struct SDL_FRect;

class ObjectFactory
{
    public:
    ObjectFactory(const ResourceManager& resourceManager);
    ~ObjectFactory() = default;
    std::unique_ptr<GameObject> CreateBrick(int brickHealth, float x, float y) const;
    std::unique_ptr<GameObject> CreateBall(const GameObject& paddle) const;
    std::unique_ptr<GameObject> CreatePaddle() const;
    std::unique_ptr<GameObject> CreateWall(SDL_FRect transform) const;

    private:
    const ResourceManager& mResourceManager;
};

#endif
