#include "GraphSearch.h"
#include <algorithm>
#include <queue>

Graph buildGraph(std::size_t vertexCount, const std::vector<Edge>& edges)
{
    Graph graph(vertexCount);

    // Make adjacency list
    for (const Edge& edge : edges) {
        const Vertex u = edge.first;
        const Vertex v = edge.second;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // Ascending order, with repeated or reversed input edges listed once.
    for (auto& neighbors : graph)
    {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(std::unique(neighbors.begin(), neighbors.end()), neighbors.end());
    }

    return graph;
}




// Helper function
std::vector<Vertex> rebuildRoute(const std::vector<Vertex>& parent, Vertex start, Vertex goal)
{
    std::vector<Vertex> route;

    for (Vertex current = goal; current != start; current = parent[current]) {
        route.push_back(current);
    }

    route.push_back(start);
    std::reverse(route.begin(), route.end());
    return route;
}

// Helper function
void visitDFS(const Graph& graph, Vertex current, std::vector<bool>& visited, std::vector<Vertex>& order)
{
    visited[current] = true;   // Record on first entry.
    order.push_back(current);

    for (const Vertex neighbor : graph[current])
    {
        if (!visited[neighbor])
            visitDFS(graph, neighbor, visited, order);
    }
    // Returning here resumes the caller's neighbor loop.
}




std::vector<Vertex> shortestPathBFS(const Graph& graph, Vertex start, Vertex goal)
{
    std::queue<Vertex> pending;
    std::vector<bool> visited(graph.size(), false);

    // Set the parent vector to all graph.size(), which is an impossible vertex
    std::vector<Vertex> parent(graph.size(), graph.size());

    // Mark when a vertex enters the queue; the start is its own parent.
    visited[start] = true;
    parent[start] = start;
    pending.push(start);

    while (!pending.empty())
    {
        const Vertex current = pending.front();
        pending.pop();

        if (current == goal)
            return rebuildRoute(parent, start, goal);

        for (const Vertex neighbor : graph[current])
        {
            if (!visited[neighbor])
            {
                visited[neighbor] = true;     // Mark on enqueue.
                parent[neighbor] = current;   // First discovery only.
                pending.push(neighbor);
            }
        }
    }

    return {};  // Goal unreachable.
}

std::vector<Vertex> depthFirstOrder(const Graph& graph, Vertex start)
{
    std::vector<bool> visited(graph.size(), false);  // Fresh state per call.
    std::vector<Vertex> order;
    visitDFS(graph, start, visited, order);
    return order;
}