#include "components/colliderComponent.h"

#include <SDL3/SDL.h>
#include "script.h"
#include "gameObject.h"

ColliderComponent::ColliderComponent(GameObject& parent) : Component(parent) {}

bool ColliderComponent::CheckCollision(ColliderComponent& otherCollider) const
{
    SDL_FRect thisTransform = mParent.GetTransform();
    SDL_FRect otherTransform = otherCollider.GetParent().GetTransform();
    
    return SDL_HasRectIntersectionFloat(&thisTransform, &otherTransform);
}

void ColliderComponent::RunCollision(ColliderComponent& otherCollider)
{
    mParent.CallScripts(&Script::OnCollision, *this, otherCollider);
}

SDL_FRect ColliderComponent::GetColliderRect() const
{
    return mParent.GetTransform();
}
