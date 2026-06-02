#include "map_entity.h"
#include <SDL3_image/SDL_image.h>
#include "../base/coordinator.hpp"
#include "../components/collision_box_component.h"
#include "../components/sprite_component.h"
#include "../components/transform_component.h"
#include "../base/texture_manager.hpp"
#include "../data/tile.h"
#include "../data/map.h"
#include "../data/spatial_hash_table.hpp"

extern Coordinator gCoordinator;
extern SDL_Renderer* gRenderer;
extern TextureManager gTextureManager;
extern SpatialHashTable gMapSpatialHashTable;

void CreateMapEntities(Map map)
{
    for (int x = 0; x < map.tiles.size(); x++)
    {
        for (int y = 0; y < map.tiles[x].size(); y++)
        {
            Tile tile = map.tiles[x][y];

            if (tile.isSolid)
            {
                Entity wall = gCoordinator.CreateEntity();
                gCoordinator.AddComponent<SpriteComponent>(wall, SpriteComponent{map.tileset.id, 0, (float)tile.tileId * map.tileset.tileSize, (float)map.tileset.tileSize, (float)map.tileset.tileSize, 0});
                gCoordinator.AddComponent<TransformComponent>(wall, TransformComponent{float(x * map.tileset.tileSize), float(y * map.tileset.tileSize), 0, 0});
                gCoordinator.AddComponent<CollisionBoxComponent>(wall, CollisionBoxComponent{wall, 0, 0, float(map.tileset.tileSize), float(map.tileset.tileSize), WALL, true});

                float x1 = float(x * map.tileset.tileSize);
                float x2 = x1 + float(map.tileset.tileSize);
                float y1 = float(y * map.tileset.tileSize);
                float y2 = y1 + float(map.tileset.tileSize);

                gMapSpatialHashTable.Insert(x1, y1, wall);
                gMapSpatialHashTable.Insert(x2, y1, wall);
                gMapSpatialHashTable.Insert(x1, y2, wall);
                gMapSpatialHashTable.Insert(x2, y2, wall);
            }
        }
    }

    gMapSpatialHashTable.CalculateParticleMap();
}