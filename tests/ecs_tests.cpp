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
