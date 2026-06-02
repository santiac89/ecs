#pragma once

#include <string>

enum EntityType {
    ENTITY_TYPE_NONE = -1,
    ENTITY_TYPE_PLAYER,
    ENTITY_TYPE_ITEM,
    ENTITY_TYPE_ENEMY,
};

struct Component {
    std::string name;
};

struct EntityConfig {
    EntityType type = ENTITY_TYPE_NONE;
};
