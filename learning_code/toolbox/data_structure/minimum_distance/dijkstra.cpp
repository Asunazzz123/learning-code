#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>

const int INF = 0x3f3f3f3f;

struct NGraph
{
    int size;
    std::vector<int> vertex;
    std::vector<std::vector<int>> graph;

    void create() {
        vertex.resize(size, 0);
        graph.resize(size);
        for (auto &row : graph) {
            row.resize(size, INF);
        }
    }
};


void dijkstra(
    const NGraph &g,
    std::vector<int> &res,
    int vertex
){
    res = g.graph[vertex];
    res[vertex] = 0;
    std::vector<bool> visited(g.size, false);
    visited[vertex] = true;

    for (int i = 1; i < g.size; ++i) {
        int u = -1;
        int min_distance = INF;
        for (int j = 0; j < g.size; ++j) {
            if (!visited[j] && res[j] < min_distance) {
                u = j;
                min_distance = res[j];
            }
        }
        if (u == -1) {
            break;
        }

        visited[u] = true;
        for (int j = 0; j < g.size; ++j) {
            if (!visited[j] && g.graph[u][j] < INF) {
                res[j] = std::min(res[j], res[u] + g.graph[u][j]);
            }
        }
    }
}

