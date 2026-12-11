#include "ecs.hpp"

Entity Registry::create() {
    Entity entity{next_id_++};
    return entity;
}

void Registry::add(Entity e, const Position& p) {
    positions_[e.id] = p;
}
Position* Registry::get_mut(Entity e) {
  auto it = positions_.find(e.id);
  if (it != positions_.end()) {
    return &(it->second);
  }
  return nullptr;
}

std::optional<Position> Registry::get(Entity e) const{
    auto it = positions_.find(e.id);
    if (it != positions_.end()) {
        return it->second;
    }
    return std::nullopt;
}