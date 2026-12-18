#include "intersections.hpp"

using namespace geometry::intersections;
using namespace geometry;

    //Method by chatgpt
    // МЕТОД СГЕНЕРИРОВАН ЧАТОМ ГПТ
[[nodiscard]] std::optional<Point2D> IntersectionVisitor::operator()(const Line& a, const Line& b) {
    const auto r = a.end - a.start;
    const auto s = b.end - b.start;
    const auto offset = b.start - a.start;
    const double denom = r.Cross(s);

    if (denom == 0.0) {
        // При наложении хотя бы один конец лежит на обоих отрезках.
        // Эта проверка работает и для отрезков нулевой длины.
        const auto contains = [](const Line& line, const Point2D& p) {
            const auto from_start = p - line.start;
            const auto from_end = p - line.end;
            return (line.end - line.start).Cross(from_start) == 0.0
                && from_start.Dot(from_end) <= 0.0;
        };

        const std::array<Point2D, 4> ends{a.start, a.end, b.start, b.end};
        for (const auto& p : ends) {
            if (contains(a, p) && contains(b, p)) {
                return p;
            }
        }
        return std::nullopt;
    }

    const double t = offset.Cross(s) / denom;  // Доля пути по a
    const double u = offset.Cross(r) / denom;  // Доля пути по b
    if (t < 0.0 || t > 1.0 || u < 0.0 || u > 1.0) {
        return std::nullopt;
    }
    return a.start + r * t;
}

    //Method by chatgpt
    // МЕТОД СГЕНЕРИРОВАН ЧАТОМ ГПТ
[[nodiscard]] std::optional<Point2D> IntersectionVisitor::operator()(const Line& line, const Circle& circle) {
    const auto direction = line.end - line.start;
    const auto center = circle.Center();
    const double length_sq = direction.Dot(direction);

    // Проекция центра на прямую, ограниченная концами отрезка.
    const double t = length_sq == 0.0 ? 0.0 : std::clamp(
        (center - line.start).Dot(direction) / length_sq, 0.0, 1.0);
    const auto closest = line.start + direction * t;
    const auto delta = closest - center;
    if (delta.Dot(delta) > circle.radius * circle.radius) {
        return std::nullopt;
    }
    return closest;
}