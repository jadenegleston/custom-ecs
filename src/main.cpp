#include <iostream>

#include "ecs.hpp"

int main() {
  Registry registry;
  ComponentStore<Position> position_store;
  ComponentStore<Velocity> velocity_store;

  Entity a = registry.create();
  Entity b = registry.create();
  Entity c = registry.create();

  registry.add(a, Position{0.0f, 0.0f});
  registry.add(b, Position{10.0f, 10.0f});
  registry.add(c, Position{5.0f, 5.0f});
  registry.add(a, Velocity{1.0f, 1.0f});
  registry.add(b, Velocity{-1.0f, -1.0f});

  position_store.add(a.id, Position{0.0f, 0.0f});
  position_store.add(b.id, Position{10.0f, 10.0f});
  velocity_store.add(a.id, Velocity{1.0f, 1.0f});
  velocity_store.add(b.id, Velocity{-1.0f, -1.0f});

  for (int i = 0; i < 10; ++i) {
    apply_velocity(registry, 1.0f);
    std::cout << "After " << (i + 1) << " seconds:\n";
    registry.for_each([](Entity e, Position& p) {
      std::cout << "Entity " << e.id << ": (" << p.x << ", " << p.y << ")\n";
    });
  }

  return 0;
}
