#include <gtest/gtest.h>
#include <vector>
#include "geometry.hpp"
#include "shape_utils.hpp"

TEST(ShapeUtilsTest, ParseShapes)
{
    const auto& input = "circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1";
    const std::vector<geometry::Shape>& expectedShape = {
                geometry::Circle({0,0}, 1.5),
                geometry::Line({1,2},{3,4}),
                geometry::RegularPolygon({0,0}, 2,5),
                geometry::Triangle({0,0},{1,0},{.5,1})
            };
    ASSERT_EQ(geometry::utils::ParseShapes(input), expectedShape);
}

TEST(ShapeUtilsTest, FindAllCollisionsEmpty) {
    std::vector<geometry::Shape> vec{};
    ASSERT_EQ(geometry::utils::FindAllCollisions(vec).size(), 0);
}

TEST(ShapeUtilsTest, FindAllCollisionsTwoEquals) {
    std::vector<geometry::Shape> vec{
        geometry::Circle({0,0}, 1),
        geometry::Circle({0,0}, 1)
    };
    ASSERT_EQ(geometry::utils::FindAllCollisions(vec).size(), 1);
}

TEST(ShapeUtilsTest, FindAllCollisionsNotEquals) {
    std::vector<geometry::Shape> vec{
        geometry::Circle({0,0}, 1),
        geometry::Circle({10,10}, 2)
    };
    ASSERT_EQ(geometry::utils::FindAllCollisions(vec).size(), 0);
}

TEST(ShapeUtilsTest, FindHighestShapeEmpty) {
    std::vector<geometry::Shape> vec{};
    ASSERT_FALSE(geometry::utils::FindHighestShape(vec));
}

TEST(ShapeUtilsTest, FindHighestShapeCheck) {
    std::vector<geometry::Shape> vec{
        geometry::Circle({0,0}, 1),
        geometry::Circle({10,10}, 2)
    };
    ASSERT_EQ(*geometry::utils::FindHighestShape(vec), 12);
}

TEST(ShapeUtilsTest, FindLowestShapeEmpty) {
    std::vector<geometry::Shape> vec{};
    ASSERT_FALSE(geometry::utils::FindLowestShape(vec));
}

TEST(ShapeUtilsTest, FindLowestShapeCheck) {
    std::vector<geometry::Shape> vec{
        geometry::Circle({0,0}, 1),
        geometry::Circle({10,10}, 2)
    };
    ASSERT_EQ(*geometry::utils::FindLowestShape(vec), 1);
}