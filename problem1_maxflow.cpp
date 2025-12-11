/**
 * Problem 1: Marine Protected Area Network Design
 * Reduction to Max-Flow Problem using Edmonds-Karp Algorithm
 *
 * This implementation solves the MPA network design problem by reducing it
 * to a maximum flow problem on a flow network.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <chrono>
#include <random>
#include <cstring>
#include <fstream>

using namespace std;

const int INF = numeric_limits<int>::max() / 4;  // Safer against overflow

/**
 * Edmonds-Karp Algorithm for Maximum Flow
 * Time Complexity: O(V * E^2)
 *
 * Uses BFS to find augmenting paths from source to sink
 */
class MaxFlow {
private:
    int n; // number of vertices
    vector<vector<int>> capacity;
    vector<vector<int>> adj;

    // BFS to find augmenting path
    bool bfs(int source, int sink, vector<int>& parent) {
        fill(parent.begin(), parent.end(), -1);
        parent[source] = source;
        queue<pair<int, int>> q;
        q.push({source, INF});

        while (!q.empty()) {
            int u = q.front().first;
            int flow = q.front().second;
            q.pop();

            for (int v : adj[u]) {
                if (parent[v] == -1 && capacity[u][v] > 0) {
                    parent[v] = u;
                    int new_flow = min(flow, capacity[u][v]);
                    if (v == sink) {
                        return true;
                    }
                    q.push({v, new_flow});
                }
            }
        }
        return false;
    }

public:
    MaxFlow(int vertices) : n(vertices) {
        capacity.assign(n, vector<int>(n, 0));
        adj.resize(n);
    }

    void addEdge(int u, int v, int cap) {
        if (capacity[u][v] == 0 && cap > 0) {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
        capacity[u][v] += cap;
    }

    int maxflow(int source, int sink) {
        int flow = 0;
        vector<int> parent(n);

        while (bfs(source, sink, parent)) {
            int path_flow = INF;

            // Find minimum capacity along the path
            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                path_flow = min(path_flow, capacity[u][v]);
            }

            // Update capacities
            for (int v = sink; v != source; v = parent[v]) {
                int u = parent[v];
                capacity[u][v] -= path_flow;
                capacity[v][u] += path_flow;
            }

            flow += path_flow;
        }

        return flow;
    }
};

/**
 * Marine Protected Area Network Design Problem
 *
 * Given:
 * - S: set of spawning sites with spawning capacity
 * - H: set of settlement habitat sites with carrying capacity
 * - E: ocean current connections with larval transport capacity
 *
 * Construct flow network:
 * - Source node connected to all spawning sites
 * - Spawning sites connected to settlement sites via current edges
 * - Settlement sites connected to sink node
 */
struct MPANetwork {
    int num_spawning_sites;
    int num_settlement_sites;
    vector<int> spawning_capacity;
    vector<int> settlement_capacity;
    vector<tuple<int, int, int>> currents; // (spawning_idx, settlement_idx, capacity)

    int solve() {
        // Network construction:
        // Node 0: source
        // Nodes 1 to num_spawning_sites: spawning sites
        // Nodes num_spawning_sites+1 to num_spawning_sites+num_settlement_sites: settlement sites
        // Node num_spawning_sites+num_settlement_sites+1: sink

        int total_nodes = 2 + num_spawning_sites + num_settlement_sites;
        int source = 0;
        int sink = total_nodes - 1;

        MaxFlow mf(total_nodes);

        // Add edges from source to spawning sites
        for (int i = 0; i < num_spawning_sites; i++) {
            mf.addEdge(source, 1 + i, spawning_capacity[i]);
        }

        // Add ocean current edges
        for (auto& [s_idx, h_idx, cap] : currents) {
            int spawning_node = 1 + s_idx;
            int settlement_node = 1 + num_spawning_sites + h_idx;
            mf.addEdge(spawning_node, settlement_node, cap);
        }

        // Add edges from settlement sites to sink
        for (int i = 0; i < num_settlement_sites; i++) {
            int settlement_node = 1 + num_spawning_sites + i;
            mf.addEdge(settlement_node, sink, settlement_capacity[i]);
        }

        return mf.maxflow(source, sink);
    }
};

/**
 * Generate random MPA network for testing
 */
MPANetwork generateRandomNetwork(int num_spawning, int num_settlement, double edge_probability, int seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> capacity_dist(50, 200);
    uniform_real_distribution<double> prob_dist(0.0, 1.0);

    MPANetwork network;
    network.num_spawning_sites = num_spawning;
    network.num_settlement_sites = num_settlement;

    // Generate spawning capacities
    for (int i = 0; i < num_spawning; i++) {
        network.spawning_capacity.push_back(capacity_dist(rng));
    }

    // Generate settlement capacities
    for (int i = 0; i < num_settlement; i++) {
        network.settlement_capacity.push_back(capacity_dist(rng));
    }

    // Generate ocean current connections
    for (int i = 0; i < num_spawning; i++) {
        for (int j = 0; j < num_settlement; j++) {
            if (prob_dist(rng) < edge_probability) {
                int cap = capacity_dist(rng);
                network.currents.push_back({i, j, cap});
            }
        }
    }

    return network;
}

/**
 * Run experiments to verify time complexity
 */
void runExperiments() {
    cout << "=== Problem 1: Marine Protected Area Network Design ===" << endl;
    cout << "Algorithm: Edmonds-Karp (Max-Flow)" << endl;
    cout << "Theoretical Complexity: O(V * E^2)" << endl << endl;

    cout << "Vertices,Edges,MaxFlow,Time_ms" << endl;

    vector<int> sizes = {10, 20, 30, 40, 50, 75, 100};
    double edge_prob = 0.3;

    for (int size : sizes) {
        int num_spawning = size / 2;
        int num_settlement = size / 2;

        auto network = generateRandomNetwork(num_spawning, num_settlement, edge_prob, 42);

        int total_vertices = 2 + num_spawning + num_settlement;
        int total_edges = num_spawning + num_settlement + network.currents.size();

        auto start = chrono::high_resolution_clock::now();
        int max_flow = network.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        double time_ms = duration.count() / 1000.0;

        cout << total_vertices << "," << total_edges << "," << max_flow << "," << time_ms << endl;
    }

    cout << "\n=== Sample Problem Instance ===" << endl;

    // Create a sample problem
    MPANetwork sample;
    sample.num_spawning_sites = 3;
    sample.num_settlement_sites = 3;
    sample.spawning_capacity = {100, 150, 120};
    sample.settlement_capacity = {80, 100, 90};
    sample.currents = {
        {0, 0, 50}, {0, 1, 60},
        {1, 1, 70}, {1, 2, 80},
        {2, 0, 40}, {2, 2, 50}
    };

    cout << "Spawning sites: 3" << endl;
    cout << "Settlement sites: 3" << endl;
    cout << "Ocean currents: 6" << endl;
    cout << "Maximum larval flow: " << sample.solve() << endl;
}

int main() {
    runExperiments();
    return 0;
}
