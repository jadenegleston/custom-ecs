#pragma once

#include <cstdint>
#include <optional>
#include <unordered_map>

struct Entity {
  std::uint32_t id;

  bool operator==(const Entity&) const = default;
};

struct Position {
  float x;
  float y;
};

struct Velocity {
  float xVel;
  float yVel;
};

template <typename T>
class ComponentStore {
 private:
  std::unordered_map<std::uint32_t, T> data_;

 public:
  void add(std::uint32_t entity_id, const T& v) { data_[entity_id] = v; }

  std::optional<T> get(std::uint32_t entity_id) const {
    auto it = data_.find(entity_id);
    if (it == data_.end()) return std::nullopt;
    return it->second;
  }

  T* get_mut(std::uint32_t entity_id) {
    auto it = data_.find(entity_id);
    if (it == data_.end()) return nullptr;
    return &it->second;
  }

  std::size_t size() const { return data_.size(); }

  template <typename Fn>
  void for_each(Fn&& fn) {
    for (auto& [id, value] : data_) {
      fn(id, value);
    }
  }
};

class Registry {
 private:
  std::uint32_t next_id_ = 0;
  ComponentStore<Position> positions_;
  ComponentStore<Velocity> velocities_;

 public:
  Entity create();

  void add(Entity e, const Position& p) { positions_.add(e.id, p); }
  void add(Entity e, const Velocity& v) { velocities_.add(e.id, v); }

  std::optional<Position> get(Entity e) const { return positions_.get(e.id); }
  std::optional<Velocity> get_velocity(Entity e) const { return velocities_.get(e.id); }

  Position* get_mut(Entity e) { return positions_.get_mut(e.id); }
  Velocity* get_mut_velocity(Entity e) { return velocities_.get_mut(e.id); }

  std::size_t size() const { return positions_.size(); }

  template <typename Fn>
  void for_each(Fn&& fn) {
    positions_.for_each([&fn](std::uint32_t id, Position& p) { fn(Entity{id}, p); });
  }
};

inline void apply_velocity(Registry& r, float dt) {
  r.for_each([&r, dt](Entity e, Position& p) {
    auto v = r.get_velocity(e);
    if (v) {
      p.x += v->xVel * dt;
      p.y += v->yVel * dt;
    }
  });
}