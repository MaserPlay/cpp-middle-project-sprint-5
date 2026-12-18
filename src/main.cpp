#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <format>
#include <iterator>
#include <print>
#include <random>
#include <ranges>
#include <tuple>
#include <variant>
#include <vector>

using namespace geometry;

namespace rng = std::ranges;
namespace views = std::ranges::views;

void PrintAllIntersections(const Shape &shape, std::span<const Shape> others) {
    std::println("\n=== Intersections ===");

    /*
     * Используйте ranges чтобы оставить только фигуры,
     * поддерживающие возможность находить пересечения между собой
     *
     * Затем примените монадический интерфейс для обработки результатов:
     *     - Пересечение найдено в точке A между фигурами B и C
     *     - Фигуры B и C не пересекаются
     */
    std::ranges::for_each(
        others 
        | std::views::transform([&](const Shape &sh) { 
            return std::make_tuple(geometry::intersections::GetIntersectPoint(shape, sh), std::move(shape), std::move(sh)); 
        }),
        [&](const std::tuple<std::optional<Point2D>, Shape, Shape> &in) {
            const auto &[maybePoint, shapeA, shapeB] = in;
            if (maybePoint) {
                std::println("Figures {} and {} intersect at {}.", shapeA, shapeB, *maybePoint);
            } else {
                std::println("Figures {} and {} don`t intersect.", shapeA, shapeB);
            }
        });
}

void PrintDistancesFromPointToShapes(Point2D p, std::span<const Shape> shapes) {
    std::println("\n=== Distance from Point Test ===");

    static std::mt19937 gen(std::random_device{}());

    /*
     * Используйте ranges чтобы выбрать любые 5 фигур из списка.
     * Затем найдите расстояния от заданной точки до всех выбранных фигур.
     * Выведите результат в формате "Расстояние от точки P до фигуры S равно D"
     */
    std::vector<Shape> vec;

    std::ranges::sample(shapes, std::back_inserter(vec), 5, gen);

    std::ranges::for_each(
        vec
        | std::views::transform([&](const Shape& sh){
            return std::make_tuple(queries::DistanceToPoint(sh, p), sh, p);
        }), 
        [&](const std::tuple<double, const Shape, Point2D>& in){
            const auto &[dist, shape, point] = in;
            std::println("Distance from {} to {} is {}.", shape, point, dist);
        }
    );
}

void PerformShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Найти все пересечения между фигурами используя метод Bounding Box
     *     - Найти самую высокую фигуру (чья высота наибольшая)expected
     *     - Вывести расстояние между любыми двумя фигурами, которые поддерживают данную функциональность
     */
    auto highestShape = geometry::utils::FindHighestShape(shapes);
    if (highestShape) {
        std::println("Highest shape is {}.", *highestShape);
    } else {
        std::println("Highest shape doesn`t finded.");
    }

    std::ranges::for_each(utils::FindAllCollisions(shapes), [](const std::pair<Shape, Shape>& p){
        const auto& [a, b] = p;
        std::println("{} and {} are collided.", a, b);
    });

    auto distanceShape = std::views::cartesian_product(shapes, shapes) 
            | std::views::transform([](const std::pair<const Shape, const Shape>& p){
                return std::make_tuple(std::visit(geometry::queries::ShapeToShapeDistanceVisitor(), p.first, p.second), p.first, p.second);
            })
            | std::views::filter([](const auto& t){
                const auto& [maybeDist, a, b] = t;
                return maybeDist.has_value();
            })
            | std::views::take(1)
            | std::ranges::to<std::vector>();
    
    if (distanceShape.empty()) {
        std::println("Element with distance doesn`t finded.");
    } else {
        const auto& [maybeDist, a, b] = distanceShape[0];
        std::println("Distance from {} to {} is {}.", a, b, *maybeDist);
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    /*
     * Используйте ranges и созданные классы чтобы:
     *     - Вывести 3 любые фигуры, которые находятся выше 50.0
     *     - Вывести фигуры с наименьшей и с наибольшей высотами
     */

    std::ranges::for_each(shapes
        | std::views::filter([](const Shape& sh){
            return queries::GetHeight(sh) > 50;
        })
        | std::views::take(3), 
        [](const Shape& sh){
            std::println("{} is Highest that 50", sh);
        }
    );

    std::println("{}", geometry::utils::FindHighestShape(shapes)
                     .transform([](const auto &sh) { return std::format("Highest shape is {}.", sh); })
                     .value_or("Highest shape wasn't found."));
                     
    std::println("{}", geometry::utils::FindLowestShape(shapes)
                     .transform([](const auto &sh) { return std::format("Lowest shape is {}.", sh); })
                     .value_or("Lowest shape wasn't found."));
}

int main() {
    std::vector<Shape> shapes = utils::ParseShapes("circle 0 0 1.5; line 1 2 3 4; polygon 0 0 2 5; triangle 0 0 1 0 0.5 1; polygon 0 0 1 2; badshape; circle 0 0 -1");
    std::println("Parsed {} shapes", shapes.size());

    // Выведите индекс каждой фигуры и её высоту

    //
    // Вызываем разработанные функции
    //
    
    // МОЖНО ЖЕ ПОДОБНУЮ ФИЛЬТРАЦИЮ ДЕЛАТЬ? ИНАЧЕ МЕТОД НИЖЕ исключение выкинет . 
    // ИЗМЕНИТЬ ИСХОДНЫЕ ДАННЫЕ НЕЛЬЗЯ. 
    const auto intersectionsShapes = shapes
        | std::views::filter([](const Shape& sh){
            return std::holds_alternative<Circle>(sh) ||
                std::holds_alternative<Line>(sh);
        })
        | std::ranges::to<std::vector>();
    PrintAllIntersections(intersectionsShapes[0], intersectionsShapes);

    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);

    PerformShapeAnalysis(shapes);

    PerformExtraShapeAnalysis(shapes);

    //
    // Рисуем все фигуры
    //
    // Важно: после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 2ой график
    //
    geometry::visualization::Draw(shapes);

    //
    // Формируем список из вершин всех фигур
    //
    std::vector<Point2D> points {};

    //
    // Находим список точек, для построения выпуклой оболочки - convex hull - алгоритмом Грэхема 
    // Создаём из них объект класса `Polygon` и добавляем его в список shapes
    // Рисуем все фигуры
    //
    
    std::ranges::for_each(shapes, [&points](const auto& shape){
        shape.visit([&points](const auto& sh){
            points.append_range(sh.Vertices());
        });
    });

    const auto grahamResult = convex_hull::GrahamScan(points);

    if (!grahamResult) {
        throw grahamResult.error();
    }
    shapes.push_back(Polygon(grahamResult.value()));


    geometry::visualization::Draw(shapes);

    //
    // после изучения графика - нажмите Enter чтобы продолжить выполнение и построить 3ий график
    //

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        //
        // Используйте список точек points или свой, чтобы
        // выполнить алгоритм триангуляции Делоне алгоритмом Боуэра-Ватсона
        //
        // После успешного завершения алгоритма - выведите результат для проверки
        // используя geometry::visualization::Draw
        //
        const auto triangulationResult = triangulation::DelaunayTriangulation(points);

        if (triangulationResult) {
            geometry::visualization::Draw(triangulationResult.value());
        } else {
            std::println("{}", triangulationResult.error());
        }
    }
    return 0;
}