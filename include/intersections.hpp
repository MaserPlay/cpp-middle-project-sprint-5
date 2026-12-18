#pragma once
#include "geometry.hpp"
#include "queries.hpp"
#include <cmath>
#include <optional>
#include <algorithm>

namespace geometry::intersections {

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

    //Method by chatgpt
    //МЕТОД СГЕНЕРИРОВАН ЧАТОМ ГПТ
    [[nodiscard]] std::optional<Point2D> operator()(const Line& a, const Line& b);

    //Method by chatgpt
    //МЕТОД СГЕНЕРИРОВАН ЧАТОМ ГПТ
    [[nodiscard]] std::optional<Point2D> operator()(const Line& line, const Circle& circle) ;
    [[nodiscard]] inline std::optional<Point2D> operator()(const Circle& line, const Line& circle) {
        return (*this)(circle, line);
    }
    
    [[nodiscard]] std::optional<Point2D> operator()(const Circle& a, const Circle& b) {
        const auto centerDist = a.center_p.DistanceTo(b.center_p);
        if (centerDist < 0) {
            return (*this)(b,a); // The arguments need to be swapped
        }
        if (centerDist - a.radius - b.radius > 0) {
            return std::nullopt; // They are too far
        }
        double fract = (a.radius / (b.radius + a.radius)); // must be non zero
        return ((b.center_p - a.center_p) * fract) + a.center_p;
    }
    std::optional<Point2D> operator()(const auto& a, const auto& b) {
        // СОГЛАСНО ПРАКТИКУМУ ТУТ НАДО ВЫКИНУТЬ ИСКЛЮЧЕНИЕ
        throw std::logic_error("Unsupported types");
        return std::nullopt;
    }
};

[[nodiscard]] inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}


}  // namespace geometry::intersections