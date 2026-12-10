#include <iostream>

#include "ecs.hpp"

int main() {
  Registry registry;
  Entity a = registry.create();
  Entity b = registry.create();

  Position pos_a{1.0f, 2.0f};
  Position pos_b{3.0f, 4.0f};

  registry.add(a, pos_a);
  registry.add(b, pos_b);

  std::cout << "Entity A ID: " << a.id << std::endl;
  std::cout << "Entity B ID: " << b.id << std::endl;

  auto pos_a_opt = registry.get(a);
  if (pos_a_opt) {
    std::cout << "Position of Entity A: (" << pos_a_opt->x << ", " << pos_a_opt->y << ")" << std::endl;
  }

  auto pos_b_opt = registry.get(b);
  if (pos_b_opt) {
    std::cout << "Position of Entity B: (" << pos_b_opt->x << ", " << pos_b_opt->y << ")" << std::endl;
  }

  return 0;
}
