#pragma once

#include <SDL3/SDL.h>
#include <unordered_map>
#include <string>
#include <cassert>
#include <format>

class TextureManager {
    public:
        SDL_Texture* GetTexture(const std::string& path) {
            assert(mTextures.find(path) != mTextures.end() && std::format("Texture not found: {}", path).c_str());
            return mTextures[path];
        }

        void SetTexture(const std::string& path, SDL_Texture* texture) {
            mTextures[path] = texture;
        }

    private:
        std::unordered_map<std::string, SDL_Texture*> mTextures;
};