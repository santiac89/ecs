#pragma once

#include <SDL3/SDL.h>
#include <unordered_map>
#include <string>
#include <cassert>
#include <format>
#include "../entities/texture.h"

class TextureManager {
    public:
        bool HasTexture(const std::string& id) {
            return (mTextures.find(id) != mTextures.end());
        }

        Texture GetTexture(const std::string& id) {
            assert(mTextures.find(id) != mTextures.end() && std::format("Texture not found: {}", id).c_str());
            return mTextures[id];
        }

        void SetTexture(const std::string& id, Texture texture) {
            mTextures[id] = texture;
        }

    private:
        std::unordered_map<std::string, Texture> mTextures;
};