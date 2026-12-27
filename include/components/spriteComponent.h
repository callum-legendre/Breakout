#ifndef SPRITECOMPONENT_H
#define SPRITECOMPONENT_H

#include "component.h"
#include <vector>

struct SDL_Texture;
struct SDL_Renderer;
struct SDL_FRect;
struct SpriteInfo;

class SpriteComponent : public Component
{
    public:
    SpriteComponent(GameObject& parent, const SpriteInfo info);
    void Render(SDL_Renderer* renderer) const; // must be a pointer because SDL is in C
    void ChangeFrame(int newFrame);

    private:
    SDL_Texture* const mTexture; // same here
    std::vector<SDL_FRect> mFrames;
    int mCurrentFrame;
};

#endif
