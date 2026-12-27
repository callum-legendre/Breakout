#include "resourceManager.h"
#include <fstream>
#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>
#include <SDL3/SDL.h>

static const std::unordered_map<std::string, SpriteType> SpriteLookup = {
    {"paddle", PADDLE},
    {"ball", BALL},
    {"brick", BRICK},
    {"wall", WALL}
};

ResourceManager::ResourceManager(SDL_Renderer* renderer, const char* filepath)
{
    std::ifstream file(filepath);

    nlohmann::json resources = nlohmann::json::parse(file);

    // get the levels
    for (const auto& [lvlName, lvlPath] : resources.at("levels").items()){
        mLevelPaths.push_back(lvlPath);
    }

    // get the sprites
    for (const auto& [spriteName, spriteData] : resources.at("sprites").items()){

        SpriteInfo info;

        std::string path = spriteData.at("path").get<std::string>();
        const char* spritePath = path.c_str();
        SDL_Surface* surface = SDL_LoadBMP(spritePath);

        info.texture = SDL_CreateTextureFromSurface(renderer, surface);

        SDL_DestroySurface(surface);

        info.textureWidth = spriteData.at("textureDimensions").at("width");
        info.textureHeight = spriteData.at("textureDimensions").at("height");

        info.spriteWidth = spriteData.at("spriteDimensions").at("width");
        info.spriteHeight = spriteData.at("spriteDimensions").at("height");

        mSprites.emplace(SpriteLookup.at(spriteName), info);
    }

    // TODO audio files
}

ResourceManager::~ResourceManager()
{
    for (const auto& [spriteName, info] : mSprites){

        SDL_DestroyTexture(info.texture);
    }
}

const std::string& ResourceManager::GetLevelPath(int levelNumber) const
{
    return mLevelPaths[levelNumber % mLevelPaths.size()];
}

SpriteInfo ResourceManager::GetTexture(SpriteType type) const
{
    return mSprites.at(type);
}
