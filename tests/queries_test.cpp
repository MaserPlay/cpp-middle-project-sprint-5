#include <gtest/gtest.h>
#include "geometry.hpp"
#include "queries.hpp"

TEST(QueriesTest, HeightCircle) { 
    ASSERT_EQ(geometry::queries::GetHeight(geometry::Circle{{0,10}, 10}), 20);
}
TEST(QueriesTest, HeightQuad) {
    ASSERT_EQ(geometry::queries::GetHeight(geometry::Rectangle{{0,10}, 100000, 10}), 20);
}

TEST(QueriesTest, BoundBoxQuad) {
    ASSERT_EQ(
        geometry::queries::GetBoundBox(geometry::Rectangle{{0,10}, 100, 10}), 
        (geometry::BoundingBox{
            0,10,
            100,20
        })
    );
}

TEST(QueriesTest, BoundBoxCircle) {
    ASSERT_EQ(
        geometry::queries::GetBoundBox(geometry::Circle{{0,10}, 20}), 
        (geometry::BoundingBox{
            -20,-10,
            20,30
        })
    );
}

TEST(QueriesTest, DistanceBetweenShapes) {
    ASSERT_EQ(
        *geometry::queries::DistanceBetweenShapes(
            geometry::Circle{{-50,0}, 10},
            geometry::Circle{{50,0}, 10}
        ), 
        80
    );
}

TEST(QueriesTest, DistanceBetweenShapesUnsupported) {
    ASSERT_FALSE(
        geometry::queries::DistanceBetweenShapes(
            geometry::Circle{{-50,0}, 10},
            geometry::Line{{50,0}, {10,10}}
        )
    );
}