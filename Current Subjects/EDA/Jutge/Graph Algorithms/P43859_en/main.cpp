#include <cmath>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

using Edge = pair<double, int>;        // {cost, destination}
using WeightedGraph = vector<vector<Edge>>;

void dijkstra(const WeightedGraph& graph, int source, vector<double>& dist, vector<int>& parent) {
    int n = graph.size();
    dist.assign(n, INFINITY);
    parent.assign(n, -1);
    vector<bool> visited(n, false);

    priority_queue<Edge, vector<Edge>, greater<Edge>> pq;
    dist[source] = 0.0;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [current_dist, u] = pq.top();
        pq.pop();

        if (!visited[u]) {
            visited[u] = true;

            for (const auto& [cost, v] : graph[u]) {
                if (dist[v] > current_dist + cost) {
                    dist[v] = current_dist + cost;
                    parent[v] = u;
                    pq.push({dist[v], v});
                }
            }
        }
    }
}

int main() {
    int n, m;
    while (cin >> n >> m) {
        WeightedGraph graph(n);
        for (int i = 0; i < m; ++i) {
            int u, v;
            double c;
            cin >> u >> v >> c;
            graph[u].push_back({c, v});
        }

        int start, target;
        cin >> start >> target;

        vector<double> dist;
        vector<int> parent;
        dijkstra(graph, start, dist, parent);

        if (dist[target] == INFINITY) {
            cout << "no path from " << start << " to " << target << '\n';
        } else {
            cout << dist[target] << '\n';
        }
    }
}
