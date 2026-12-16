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

class Registry {
private:
    std::uint32_t next_id_ = 0;
    std::unordered_map<std::uint32_t, Position> positions_;

public:
    Entity create();
    void add(Entity e, const Position& p);
    Position* get_mut(Entity e);

    template <typename Fn>
    void for_each(Fn&& fn) {
        for (auto& [id, pos] : positions_) {
            fn(Entity{id}, pos);
        }
    }

    std::optional<Position> get(Entity e) const;
};