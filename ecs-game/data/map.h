#pragma once

#include <string>
#include <vector>
#include "tileset.h"
#include "tile.h"
#include "entity_config.h"

struct Map {
    TileSet tileset;
    int width;
    int height;
    std::vector<std::vector<Tile> > tiles;
    std::vector<std::vector<EntityConfig> > entities;
};

