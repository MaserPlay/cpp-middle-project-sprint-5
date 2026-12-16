#include <gtest/gtest.h>
#include <print>
#include <stdexcept>
#include "geometry.hpp"
#include "intersections.hpp"
#include <ostream>

namespace geometry {
    inline void PrintTo(const Point2D& p, std::ostream* out) {
        *out << std::format("{}", p);
    }
}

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

TEST(IntersectionsTest, IntersectionVisitorTwoCircles2) {
    ASSERT_EQ(
        *geometry::intersections::IntersectionVisitor()(
            geometry::Circle{{0,0}, 1}, 
            geometry::Circle{{3,0}, 3}
        ),
        (geometry::Point2D{.75,0})
    );
}
