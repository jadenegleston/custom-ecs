#include "ecs.hpp"

Entity Registry::create() {
    Entity entity{next_id_++};
    return entity;
}