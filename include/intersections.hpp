#pragma once
#include "geometry.hpp"
#include "queries.hpp"
#include <cmath>
#include <optional>

namespace geometry::intersections {

// Method created by chat gpt
inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    if (queries::BoundingBoxesOverlap(shape1, shape2)) {
        BoundingBox bb1 = queries::GetBoundBox(shape1);
        BoundingBox bb2 = queries::GetBoundBox(shape2);
        
        const double left   = std::max(bb1.min_x, bb2.min_x);
        const double bottom = std::max(bb1.min_y, bb2.min_y);
        const double right  = std::min(bb1.max_x, bb2.max_x);
        const double top    = std::min(bb1.max_y, bb2.max_y);

        if (left > right || bottom > top) return std::nullopt;
        return BoundingBox{left, bottom, right, top}.Center();
    }
    return std::nullopt;
}

/*
* Класс для поиска пересечений между двумя фигурами
*
* Требуется организовать возможность нахождения пересечений только для следующих комбинаций фигур:
*    - Line   & Line
*    - Line   & Circle
*    - Circle & Circle
*
* Для всех остальных требуется выбросить исключение std::logic_error
*/
class IntersectionVisitor {
public:
    std::optional<Point2D> operator()(const Shape& a, const Shape& b) {
        return std::visit(*this, a, b);
    }
    std::optional<Point2D> operator()(const Line& a, const Line& b) {
        return GetIntersectPoint(a, b);
    }
    std::optional<Point2D> operator()(const Line& a, const Circle& b) {
        return GetIntersectPoint(a, b);
    }
    std::optional<Point2D> operator()(const Circle& a, const Circle& b) {
        return GetIntersectPoint(a, b);
    }
    std::optional<Point2D> operator()(const auto& a, const auto& b) {
        throw std::logic_error("Unsupported types");
    }
};


}  // namespace geometry::intersections