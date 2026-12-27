#ifndef RESOURCEMANAGER_H
#define RESOURCEMANAGER_H

#include <string>
#include <unordered_map>
#include <vector>

struct SDL_Texture;
struct SDL_Renderer;

struct SpriteInfo
{
    SDL_Texture* texture;
    float textureWidth;
    float textureHeight;
    float spriteWidth;
    float spriteHeight;
};

enum SpriteType
{
    PADDLE,
    BALL,
    BRICK,
    WALL
};

class ResourceManager
{
    public:
    ResourceManager(SDL_Renderer* renderer, const char* filepath);
    ~ResourceManager();

    ResourceManager(const ResourceManager&) = delete;
    ResourceManager& operator=(const ResourceManager&) = delete;
    // no copying resource manager
    // i don't foresee myself accidentally copying it but you can never be too safe

    const std::string& GetLevelPath(int levelNumber) const;
    SpriteInfo GetTexture(SpriteType type) const;

    private:
    std::vector<std::string> mLevelPaths;
    std::unordered_map<SpriteType, SpriteInfo> mSprites;
    // audio files
};

#endif
