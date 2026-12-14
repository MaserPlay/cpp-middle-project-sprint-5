#include <gtest/gtest.h>
#include <print>
#include <stdexcept>
#include "geometry.hpp"
#include "intersections.hpp"

TEST(IntersectionsTest, IntersectionVisitorThrow) { 
    ASSERT_THROW(
        geometry::intersections::IntersectionVisitor()(
            geometry::Rectangle{{0,10}, 100, 10}, 
            geometry::Rectangle{{0,10}, 100, 10}
        ), std::logic_error
    );
}

TEST(IntersectionsTest, IntersectionVisitorFarAway) { 
    ASSERT_FALSE(
        geometry::intersections::IntersectionVisitor()(
            geometry::Circle{{0,-100}, 10}, 
            geometry::Circle{{0,10}, 10}
        )
    );
}

TEST(IntersectionsTest, IntersectionVisitorTwoCircles) {
    ASSERT_EQ(
        *geometry::intersections::IntersectionVisitor()(
            geometry::Circle{{0,1}, 10}, 
            geometry::Circle{{0,10}, 10}
        ),
        (geometry::Point2D{0,5.5})
    );
}
