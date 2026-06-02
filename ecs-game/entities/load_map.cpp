#include "load_map.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <cstdint>
#include <alpaca/alpaca.h>
#include <SDL2/SDL_image.h>
#include "../data/map.h"
#include "../base/texture_manager.hpp"

extern SDL_Renderer* gRenderer;
extern TextureManager gTextureManager;

Map LoadMap(std::string path) {
    std::ifstream file(path, std::ios::binary);
    std::vector<uint8_t> bytes(std::istreambuf_iterator<char>(file), {});
    file.close();

    std::error_code ec;
    auto map = alpaca::deserialize<Map>(bytes, ec);
    
    if (ec) {
        std::cout << "Error loading tilemap: " << ec.message() << std::endl;
    }

    SDL_Texture* texture = IMG_LoadTexture(gRenderer, map.tileset.filename.c_str());
    gTextureManager.SetTexture(map.tileset.id, texture);

    return map;
}