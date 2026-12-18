#include "triangulation.hpp"

using namespace geometry::triangulation;

using namespace geometry;

std::expected<std::vector<DelaunayTriangle>, std::string> geometry::triangulation::DelaunayTriangulation(std::span<const Point2D> points) noexcept {
   if (points.size() < 3) {
        return std::unexpected(("At least three points are required for triangulation."));
    }

    auto [minX, maxX] =
        std::minmax_element(points.begin(), points.end(), [](const Point2D &a, const Point2D &b) { return a.x < b.x; });
    auto [minY, maxY] =
        std::minmax_element(points.begin(), points.end(), [](const Point2D &a, const Point2D &b) { return a.y < b.y; });

    double dx = maxX->x - minX->x;
    double dy = maxY->y - minY->y;
    double dmax = std::max(dx, dy);
    Point2D center = {(minX->x + maxX->x) / 2, (minY->y + maxY->y) / 2};

    Point2D super1 = {center.x - 20 * dmax, center.y - dmax};
    Point2D super2 = {center.x, center.y + 20 * dmax};
    Point2D super3 = {center.x + 20 * dmax, center.y - dmax};

    std::vector<DelaunayTriangle> triangles;
    triangles.emplace_back(super1, super2, super3);

    for (const Point2D &point : points) {
        std::vector<DelaunayTriangle> bad_triangles;
        std::set<Edge> polygon;

        for (const auto &triangle : triangles) {
            if (triangle.ContainsPoint(point)) {
                bad_triangles.push_back(triangle);

                Edge e1{triangle.a, triangle.b};
                Edge e2{triangle.b, triangle.c};
                Edge e3{triangle.c, triangle.a};

                if (!polygon.erase(e1))
                    polygon.insert(e1);
                if (!polygon.erase(e2))
                    polygon.insert(e2);
                if (!polygon.erase(e3))
                    polygon.insert(e3);
            }
        }

        std::erase_if(triangles, [&bad_triangles](const DelaunayTriangle &t) {
                                           return std::find_if(bad_triangles.begin(), bad_triangles.end(),
                                                               [&t](const DelaunayTriangle &bad) {
                                                                   return std::abs(t.a.x - bad.a.x) < 1e-10 &&
                                                                          std::abs(t.a.y - bad.a.y) < 1e-10 &&
                                                                          std::abs(t.b.x - bad.b.x) < 1e-10 &&
                                                                          std::abs(t.b.y - bad.b.y) < 1e-10 &&
                                                                          std::abs(t.c.x - bad.c.x) < 1e-10 &&
                                                                          std::abs(t.c.y - bad.c.y) < 1e-10;
                                                               }) != bad_triangles.end();
                                       });

        for (const Edge &edge : polygon) {
            triangles.emplace_back(edge.p1, edge.p2, point);
        }
    }
    std::erase_if(triangles, [&super1, &super2, &super3](const DelaunayTriangle &t) {
                           return (std::abs(t.a.x - super1.x) < 1e-10 && std::abs(t.a.y - super1.y) < 1e-10) ||
                                  (std::abs(t.a.x - super2.x) < 1e-10 && std::abs(t.a.y - super2.y) < 1e-10) ||
                                  (std::abs(t.a.x - super3.x) < 1e-10 && std::abs(t.a.y - super3.y) < 1e-10) ||
                                  (std::abs(t.b.x - super1.x) < 1e-10 && std::abs(t.b.y - super1.y) < 1e-10) ||
                                  (std::abs(t.b.x - super2.x) < 1e-10 && std::abs(t.b.y - super2.y) < 1e-10) ||
                                  (std::abs(t.b.x - super3.x) < 1e-10 && std::abs(t.b.y - super3.y) < 1e-10) ||
                                  (std::abs(t.c.x - super1.x) < 1e-10 && std::abs(t.c.y - super1.y) < 1e-10) ||
                                  (std::abs(t.c.x - super2.x) < 1e-10 && std::abs(t.c.y - super2.y) < 1e-10) ||
                                  (std::abs(t.c.x - super3.x) < 1e-10 && std::abs(t.c.y - super3.y) < 1e-10);
                       });

    return triangles;
}