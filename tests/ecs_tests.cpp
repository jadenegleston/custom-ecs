#include <gtest/gtest.h>

#include "ecs.hpp"

TEST(EcsTest, CreateEntity) {
    Registry registry;
    Entity entity1 = registry.create();
    Entity entity2 = registry.create();

    EXPECT_EQ(entity1.id, 0);
    EXPECT_EQ(entity2.id, 1);

    EXPECT_NE(entity1, entity2);
}

TEST(EcsTest, AddAndGetPosition) {
    Registry registry;
    Entity entity = registry.create();
    Position pos{1.0f, 2.0f};

    Entity bare = registry.create();

    registry.add(entity, pos);
    auto retrieved_pos = registry.get(entity);

    ASSERT_TRUE(retrieved_pos.has_value());
    EXPECT_FLOAT_EQ(retrieved_pos->x, pos.x);
    EXPECT_FLOAT_EQ(retrieved_pos->y, pos.y);
    EXPECT_FALSE(registry.get(bare).has_value());
}

TEST(ECSTest, GetMutablePosition) { 
  Registry registry;
  Entity entity = registry.create();
  Entity bare = registry.create();
  Position pos{5.0f, 10.0f};
  registry.add(entity, pos);
  auto mutable_pos = registry.get_mut(entity);

  ASSERT_NE(mutable_pos, nullptr);

  mutable_pos->x = 15.0f;

  EXPECT_FLOAT_EQ(mutable_pos->y, pos.y);
  EXPECT_FLOAT_EQ(registry.get(entity)->x, 15.0f);

  EXPECT_EQ(registry.get_mut(bare), nullptr);
}

TEST(EcsTest, ForEachPosition) {
    Registry registry;
    Entity entity1 = registry.create();
    Entity entity2 = registry.create();
    Entity bare = registry.create();

    Position pos1{1.0f, 2.0f};
    Position pos2{3.0f, 4.0f};

    registry.add(entity1, pos1);
    registry.add(entity2, pos2);

    std::unordered_map<std::uint32_t, Position> expected_positions = {
        {entity1.id, pos1},
        {entity2.id, pos2}
    };

    registry.for_each([&expected_positions](Entity e, Position& p) {
        auto it = expected_positions.find(e.id);
        ASSERT_NE(it, expected_positions.end());
        EXPECT_FLOAT_EQ(it->second.x, p.x);
        EXPECT_FLOAT_EQ(it->second.y, p.y);
        expected_positions.erase(it);
    });
    EXPECT_TRUE(expected_positions.empty());
    EXPECT_FALSE(registry.get(bare).has_value());
}

TEST(EcsTest, ForEachMutates) {
    Registry registry;
    Entity entity1 = registry.create();
    Entity entity2 = registry.create();

    Position pos{1.0f, 2.0f};
    Position pos2{3.0f, 4.0f};

    registry.add(entity1, pos);
    registry.add(entity2, pos2);

    registry.for_each([](Entity, Position& p) {
        p.x = 0.0f;
    });

    EXPECT_FLOAT_EQ(registry.get(entity1)->x, 0.0f);
    EXPECT_FLOAT_EQ(registry.get(entity2)->x, 0.0f);
}
TEST(EcsTest, AddAndGetVelocity) {
    Registry registry;
    Entity entity = registry.create();
    Velocity vel{1.0f, 2.0f};
    Entity bare = registry.create();
    registry.add(entity, vel);
    auto retrieved_vel = registry.get_velocity(entity);
    ASSERT_TRUE(retrieved_vel.has_value());
    EXPECT_FLOAT_EQ(retrieved_vel->xVel, vel.xVel);
    EXPECT_FLOAT_EQ(retrieved_vel->yVel, vel.yVel);
    EXPECT_FALSE(registry.get_velocity(bare).has_value());
}
TEST(EcsTest, GetMutableVelocity) {
  Registry registry;
  Entity entity = registry.create();
  Entity bare = registry.create();
  Velocity vel{5.0f, 10.0f};
  registry.add(entity, vel);
  auto mutable_vel = registry.get_mut_velocity(entity);
  ASSERT_NE(mutable_vel, nullptr);
  mutable_vel->xVel = 15.0f;
  EXPECT_FLOAT_EQ(mutable_vel->yVel, vel.yVel);
  EXPECT_FLOAT_EQ(registry.get_velocity(entity)->xVel, 15.0f);
  EXPECT_EQ(registry.get_mut_velocity(bare), nullptr);
}