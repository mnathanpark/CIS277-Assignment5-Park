#include <iostream>
#include <string_view>
#include <vector>
#include "GraphSearch.h"

constexpr std::string_view labels = "ABCDEF";
constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5;

std::vector<Edge> campusEdges(bool closeCE = false, bool closeEF = false)
{
    std::vector<Edge> edges = {{A, B}, {A, C}, {B, D}};

    if (!closeCE) {
        edges.emplace_back(C, E);
    }

    edges.emplace_back(D, E);

    if (!closeEF) {
        edges.emplace_back(E, F);
    }

    return edges;
}



void printRoute(const std::vector<Vertex>& route)
{
    if (route.empty()) {
        std::cout << "Empty path";
        return;
    }

    for (std::size_t i = 0; i < route.size(); ++i) {
        if (i > 0) {
            std::cout << " -> ";
        }

        std::cout << labels[route[i]];
    }

    const auto walkways = route.size() - 1;
    std::cout << " (" << walkways << (walkways == 1 ? " walkway)" : " walkways)");
}

void printOrder(const std::vector<Vertex>& order)
{
    for (std::size_t i = 0; i < order.size(); ++i) {
        if (i > 0) {
            std::cout << ", ";
        }

        std::cout << labels[order[i]];
    }
}

bool runCase(std::string_view name, const Graph& graph, Vertex start, Vertex goal,
             const std::vector<Vertex>& expectedPath,
             const std::vector<Vertex>& expectedOrder)
{
    const auto path = shortestPathBFS(graph, start, goal);
    const auto order = depthFirstOrder(graph, start);
    const bool pathOk = (path == expectedPath);
    const bool orderOk = (order == expectedOrder);

    std::cout << "== " << name << " ==\n";
    std::cout << "BFS path:  ";
    printRoute(path);
    std::cout << (pathOk ? " [PASS]\n" : " [FAIL]\n");
    std::cout << "DFS order: ";
    printOrder(order);
    std::cout << (orderOk ? " [PASS]\n\n" : " [FAIL]\n\n");
    return pathOk && orderOk;
}




int main()
{
    int failures = 0;
    const std::size_t n = labels.size();

    failures += !runCase("Original campus, A to F",
                         buildGraph(n, campusEdges()), A, F,
                         {A, C, E, F}, {A, B, D, E, C, F});
    failures += !runCase("C-E closed, A to F",
                         buildGraph(n, campusEdges(true)), A, F,
                         {A, B, D, E, F}, {A, B, D, E, F, C});
    failures += !runCase("E-F closed, A to F",
                         buildGraph(n, campusEdges(false, true)), A, F,
                         {}, {A, B, D, E, C});
    failures += !runCase("Original campus, A to A",
                         buildGraph(n, campusEdges()), A, A,
                         {A}, {A, B, D, E, C, F});

    std::cout << (failures == 0 ? "All demo cases passed.\n" : "Some demo cases failed.\n");
    return failures == 0 ? 0 : 1;
}