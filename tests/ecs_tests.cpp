#include <gtest/gtest.h>

#include "ecs.hpp"

TEST(Ecs, Ready) { EXPECT_EQ(ecs_ready(), 42); }
