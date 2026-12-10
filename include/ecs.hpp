#pragma once

#include <cstdint>
#include <unordered_map>

struct Entity {
    std::uint32_t id;

    bool operator==(const Entity&) const = default;
};

struct Position {
    float x;
    float y;
};

class Registry {
private:
    std::uint32_t next_id_ = 0;
    std::unordered_map<std::uint32_t, Position> positions_;

public:
    Registry() = default;
    ~Registry() = default;

    Entity create();
    void add(Entity e, const Position& p);

    std::optional<Position> get(Entity e) const;
};