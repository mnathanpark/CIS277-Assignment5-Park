#include <iostream>
#include <string>
#include <vector>
#include "../GraphSearch.h"


constexpr Vertex A = 0, B = 1, C = 2, D = 3, E = 4, F = 5, G = 6;

int totalChecks = 0;
int failedChecks = 0;

std::string show(const std::vector<Vertex>& v)
{
    if (v.empty())
        return "{}";
    std::string text = "{";
    for (std::size_t i = 0; i < v.size(); ++i)
    {
        if (i > 0) {
            text += ", ";
        }

        text += static_cast<char>('A' + v[i]);
    }
    return text + "}";
}

std::string show(const Graph& g)
{
    std::string text;
    for (std::size_t i = 0; i < g.size(); ++i)
    {
        if (i > 0) {
            text += " ";
        }

        text += static_cast<char>('A' + i);
        text += ":" + show(g[i]);
    }
    return g.empty() ? "(no rows)" : text;
}

void report(const std::string& name, const std::string& expected, const std::string& actual, bool passed)
{
    ++totalChecks;
    if (!passed) {
        ++failedChecks;
    }

    std::cout << (passed ? "[PASS] " : "[FAIL] ") << name << "\n"
              << "       expected: " << expected << "\n"
              << "       actual:   " << actual << "\n";
}

void checkVec(const std::string& name, const std::vector<Vertex>& expected, const std::vector<Vertex>& actual)
{
    report(name, show(expected), show(actual), expected == actual);
}

void checkGraph(const std::string& name, const Graph& expected, const Graph& actual)
{
    report(name, show(expected), show(actual), expected == actual);
}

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

void testGraphConstruction()
{
    std::cout << "--- Graph construction ---\n";

    checkGraph("Original campus adjacency lists",
               {{B, C}, {A, D}, {A, E}, {B, E}, {C, D, F}, {E}},
               buildGraph(6, campusEdges()));

    checkGraph("Walkways are two-way (single edge A-B)",
               {{B}, {A}},
               buildGraph(2, {{A, B}}));

    checkGraph("Neighbors sorted ascending (edges given out of order)",
               {{B, C, D}, {A}, {A}, {A}},
               buildGraph(4, {{A, D}, {A, B}, {A, C}}));

    checkGraph("Repeated edge listed once",
               {{B}, {A}},
               buildGraph(2, {{A, B}, {A, B}}));

    checkGraph("Reversed duplicate edge listed once",
               {{B}, {A}},
               buildGraph(2, {{A, B}, {B, A}}));

    checkGraph("Isolated vertices keep an empty row",
               {{B}, {A}, {}, {}},
               buildGraph(4, {{A, B}}));

    checkGraph("Empty graph (0 vertices)", {}, buildGraph(0, {}));
}

void testBFS()
{
    std::cout << "\n--- BFS ---\n";
    const Graph original = buildGraph(6, campusEdges());

    checkVec("BFS original campus, A to F", {A, C, E, F},
             shortestPathBFS(original, A, F));
    checkVec("BFS C-E closed, A to F", {A, B, D, E, F},
             shortestPathBFS(buildGraph(6, campusEdges(true)), A, F));
    checkVec("BFS E-F closed, A to F (unreachable)", {},
             shortestPathBFS(buildGraph(6, campusEdges(false, true)), A, F));
    checkVec("BFS original campus, A to A", {A},
             shortestPathBFS(original, A, A));
    checkVec("BFS reverse direction, F to A", {F, E, C, A},
             shortestPathBFS(original, F, A));
    checkVec("BFS adjacent vertices, A to B", {A, B},
             shortestPathBFS(original, A, B));
    checkVec("BFS single-vertex graph, A to A", {A},
             shortestPathBFS(buildGraph(1, {}), A, A));
    checkVec("BFS isolated vertex as start, G to A", {},
             shortestPathBFS(buildGraph(7, campusEdges()), G, A));
}

void testDFS()
{
    std::cout << "\n--- DFS ---\n";
    const Graph original = buildGraph(6, campusEdges());

    checkVec("DFS original campus from A", {A, B, D, E, C, F},
             depthFirstOrder(original, A));
    checkVec("DFS C-E closed from A", {A, B, D, E, F, C},
             depthFirstOrder(buildGraph(6, campusEdges(true)), A));
    checkVec("DFS E-F closed from A (F unreachable)", {A, B, D, E, C},
             depthFirstOrder(buildGraph(6, campusEdges(false, true)), A));
    checkVec("DFS original campus from F", {F, E, C, A, B, D},
             depthFirstOrder(original, F));
    checkVec("DFS single-vertex graph", {A},
             depthFirstOrder(buildGraph(1, {}), A));
    checkVec("DFS only reaches start's component (G isolated)", {A, B, D, E, C, F},
             depthFirstOrder(buildGraph(7, campusEdges()), A));
}

void testRequiredCases()
{
    std::cout << "\n--- Required cases (BFS path / DFS order) ---\n";
    struct Case
    {
        const char* name;
        Graph graph;
        std::vector<Vertex> path;
        std::vector<Vertex> order;
    };
    const std::vector<Case> cases = {
        {"Original campus, A to F", buildGraph(6, campusEdges()),
         {A, C, E, F}, {A, B, D, E, C, F}},
        {"Close C-E, A to F", buildGraph(6, campusEdges(true)),
         {A, B, D, E, F}, {A, B, D, E, F, C}},
        {"Close E-F, A to F", buildGraph(6, campusEdges(false, true)),
         {}, {A, B, D, E, C}},
        {"Original campus, A to A", buildGraph(6, campusEdges()),
         {A}, {A, B, D, E, C, F}},
    };
    for (const auto& c : cases)
    {
        const Vertex goal = (std::string(c.name).find("A to A") != std::string::npos) ? A : F;
        checkVec(std::string(c.name) + " [BFS]", c.path,
                 shortestPathBFS(c.graph, A, goal));
        checkVec(std::string(c.name) + " [DFS]", c.order,
                 depthFirstOrder(c.graph, A));
    }
}

void testChangedInputs()
{
    std::cout << "\n--- Changed-input cases (my own) ---\n";

    // Change 1: open a new shortcut walkway A-E.
    auto shortcutEdges = campusEdges();
    shortcutEdges.emplace_back(A, E);
    const Graph shortcut = buildGraph(6, shortcutEdges);
    checkVec("Added A-E shortcut, BFS A to F", {A, E, F},
             shortestPathBFS(shortcut, A, F));
    checkVec("Added A-E shortcut, DFS from A", {A, B, D, E, C, F},
             depthFirstOrder(shortcut, A));

    // Change 2: close both A-C and B-D so the map splits in two.
    const Graph split = buildGraph(6, {{A, B}, {C, E}, {D, E}, {E, F}});
    checkVec("Split map (A-B apart from C-D-E-F), BFS A to F", {},
             shortestPathBFS(split, A, F));
    checkVec("Split map, DFS from A reaches only A and B", {A, B},
             depthFirstOrder(split, A));
    checkVec("Split map, DFS from C", {C, E, D, F},
             depthFirstOrder(split, C));
}

void testGraphUnchangedAndRepeatable()
{
    std::cout << "\n--- Graph unchanged / fresh state ---\n";
    const Graph graph = buildGraph(6, campusEdges());
    const Graph before = graph;

    const auto firstDfs = depthFirstOrder(graph, A);
    const auto secondDfs = depthFirstOrder(graph, A);
    checkVec("Calling DFS twice gives the same order (fresh visited state)",
             firstDfs, secondDfs);

    shortestPathBFS(graph, A, F);
    depthFirstOrder(graph, A);
    checkGraph("Searches leave the graph unchanged", before, graph);

    // The DFS from a different start must not be affected by an earlier call.
    depthFirstOrder(graph, A);
    checkVec("DFS from F after a DFS from A is unaffected", {F, E, C, A, B, D},
             depthFirstOrder(graph, F));
}





int main()
{
    testGraphConstruction();
    testBFS();
    testDFS();
    testRequiredCases();
    testChangedInputs();
    testGraphUnchangedAndRepeatable();

    std::cout << "\n" << (totalChecks - failedChecks) << " of " << totalChecks
              << " checks passed.\n";
    return failedChecks == 0 ? 0 : 1;
}