#include "gameObject.h"
#include "vector2.h"
#include "component.h"
#include "script.h"

GameObject::GameObject(SDL_FRect transform)
{
    mTransform = transform;
}

GameObject::~GameObject() = default;

SDL_FRect GameObject::GetTransform() const
{
    return mTransform;
}

Vector2 GameObject::GetPosition() const
{
    return Vector2(mTransform.x, mTransform.y);
}

void GameObject::SetPosition(Vector2 newPos) // TODO: investigate performance of passing a struct by value like this?
{
    mTransform.x = newPos.x;
    mTransform.y = newPos.y;
}

void GameObject::MovePosition(Vector2 direction)
{
    mTransform.x += direction.x;
    mTransform.y += direction.y;
}

void GameObject::Destroy()
{
    mAlive = false;
}

bool GameObject::GetAlive() const
{
    return mAlive;
}
