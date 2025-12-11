/**
 * Problem 2: Wildlife Corridor Design
 * Reduction to Steiner Tree Problem (NP-Complete)
 *
 * This implementation provides a greedy approximation algorithm for the
 * Steiner Tree problem to solve wildlife corridor design.
 */

#include <iostream>
#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <chrono>
#include <random>
#include <set>
#include <cmath>

using namespace std;

const int INF = numeric_limits<int>::max() / 2;

/**
 * Graph representation with weighted edges
 */
struct Edge {
    int to;
    int weight;
};

/**
 * Dijkstra's algorithm for shortest paths with parent tracking
 * Used as a subroutine in the greedy Steiner Tree algorithm
 * Returns pair of (distances, parents) for path reconstruction
 */
pair<vector<int>, vector<int>> dijkstra_with_parent(const vector<vector<Edge>>& graph, int source) {
    int n = graph.size();
    vector<int> dist(n, INF);
    vector<int> parent(n, -1);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        if (d > dist[u]) continue;

        for (const Edge& e : graph[u]) {
            if (dist[u] + e.weight < dist[e.to]) {
                dist[e.to] = dist[u] + e.weight;
                parent[e.to] = u;
                pq.push({dist[e.to], e.to});
            }
        }
    }

    return {dist, parent};
}

/**
 * Greedy approximation algorithm for Steiner Tree
 * Based on the shortest path heuristic
 *
 * Algorithm:
 * 1. Start with an arbitrary terminal
 * 2. Repeatedly add the closest terminal (and path to it) to the tree
 * 3. Continue until all terminals are connected
 *
 * This is a practical heuristic that provides good empirical performance
 * Time Complexity: O(k * (V log V + E)) where k is number of terminals
 */
class SteinerTreeGreedy {
private:
    int n;
    vector<vector<Edge>> graph;
    set<int> terminals;

public:
    SteinerTreeGreedy(int vertices) : n(vertices) {
        graph.resize(n);
    }

    void addEdge(int u, int v, int weight) {
        graph[u].push_back({v, weight});
        graph[v].push_back({u, weight});
    }

    void addTerminal(int v) {
        terminals.insert(v);
    }

    pair<int, set<int>> solve() {
        if (terminals.empty()) return {0, {}};

        set<int> tree_nodes;
        set<int> remaining_terminals = terminals;

        // Start with an arbitrary terminal
        int start = *remaining_terminals.begin();
        tree_nodes.insert(start);
        remaining_terminals.erase(start);

        int total_cost = 0;

        // Greedily add closest terminals
        while (!remaining_terminals.empty()) {
            int min_dist = INF;
            int best_terminal = -1;
            int best_tree_node = -1;
            vector<int> best_parent;

            // Find closest terminal to current tree
            for (int tree_node : tree_nodes) {
                auto [dist, parent] = dijkstra_with_parent(graph, tree_node);

                for (int terminal : remaining_terminals) {
                    if (dist[terminal] < min_dist) {
                        min_dist = dist[terminal];
                        best_terminal = terminal;
                        best_tree_node = tree_node;
                        best_parent = parent;
                    }
                }
            }

            // Add the path to tree
            if (best_terminal != -1) {
                total_cost += min_dist;

                // Reconstruct path from best_terminal back to best_tree_node
                int cur = best_terminal;
                while (cur != best_tree_node && cur != -1) {
                    tree_nodes.insert(cur);
                    cur = best_parent[cur];
                }
                tree_nodes.insert(best_tree_node);
                
                remaining_terminals.erase(best_terminal);
            }
        }

        return {total_cost, tree_nodes};
    }

    int getVertexCount() const { return n; }
    int getEdgeCount() const {
        int count = 0;
        for (const auto& adj : graph) {
            count += adj.size();
        }
        return count / 2; // Undirected graph
    }
    int getTerminalCount() const { return terminals.size(); }
};

/**
 * Wildlife Corridor Design Problem
 *
 * Given:
 * - Set of critical habitat patches (terminals) that must be connected
 * - Set of potential corridor locations (Steiner nodes)
 * - Edge weights representing corridor construction costs
 *
 * Objective: Find minimum cost network connecting all critical habitats
 *
 * This is exactly the Steiner Tree problem in graphs, which is NP-Complete
 */
struct CorridorNetwork {
    int num_vertices;
    vector<int> critical_habitats;
    vector<tuple<int, int, int>> potential_corridors; // (u, v, cost)

    pair<int, set<int>> solve() {
        SteinerTreeGreedy steiner(num_vertices);

        // Add all edges
        for (auto& [u, v, cost] : potential_corridors) {
            steiner.addEdge(u, v, cost);
        }

        // Mark critical habitats as terminals
        for (int habitat : critical_habitats) {
            steiner.addTerminal(habitat);
        }

        return steiner.solve();
    }
};

/**
 * Generate random corridor network for testing
 */
CorridorNetwork generateRandomCorridorNetwork(int vertices, double edge_prob, int num_terminals, int seed) {
    mt19937 rng(seed);
    uniform_int_distribution<int> weight_dist(10, 100);
    uniform_real_distribution<double> prob_dist(0.0, 1.0);

    CorridorNetwork network;
    network.num_vertices = vertices;

    // Select random critical habitats
    set<int> terminal_set;
    uniform_int_distribution<int> vertex_dist(0, vertices - 1);
    while (terminal_set.size() < (size_t)num_terminals) {
        terminal_set.insert(vertex_dist(rng));
    }
    network.critical_habitats = vector<int>(terminal_set.begin(), terminal_set.end());

    // Generate potential corridors
    for (int i = 0; i < vertices; i++) {
        for (int j = i + 1; j < vertices; j++) {
            if (prob_dist(rng) < edge_prob) {
                int cost = weight_dist(rng);
                network.potential_corridors.push_back({i, j, cost});
            }
        }
    }

    return network;
}

/**
 * Run experiments to assess the greedy algorithm's performance
 * Using fixed seed (42) for reproducibility
 */
void runExperiments() {
    cout << "=== Problem 2: Wildlife Corridor Design ===" << endl;
    cout << "Algorithm: Greedy Steiner Tree Approximation" << endl;
    cout << "Problem Class: NP-Complete (via reduction to Steiner Tree)" << endl;
    cout << "Random seed: 42 (for reproducibility)" << endl << endl;

    cout << "Vertices,Edges,Terminals,MinCost,TreeNodes,Time_ms" << endl;

    vector<int> sizes = {10, 20, 30, 40, 50, 75, 100, 150, 200};
    double edge_prob = 0.3;

    for (int size : sizes) {
        int num_terminals = max(3, size / 5); // 20% terminals

        auto network = generateRandomCorridorNetwork(size, edge_prob, num_terminals, 42);

        auto start = chrono::high_resolution_clock::now();
        auto [min_cost, tree_nodes] = network.solve();
        auto end = chrono::high_resolution_clock::now();

        auto duration = chrono::duration_cast<chrono::microseconds>(end - start);
        double time_ms = duration.count() / 1000.0;

        cout << network.num_vertices << ","
             << network.potential_corridors.size() << ","
             << network.critical_habitats.size() << ","
             << min_cost << ","
             << tree_nodes.size() << ","
             << time_ms << endl;
    }

    cout << "\n=== Sample Problem Instance ===" << endl;

    // Create a sample problem
    CorridorNetwork sample;
    sample.num_vertices = 7;
    sample.critical_habitats = {0, 3, 6}; // Three critical habitat patches
    sample.potential_corridors = {
        {0, 1, 20}, {0, 2, 30},
        {1, 2, 15}, {1, 3, 25},
        {2, 3, 20}, {2, 4, 35},
        {3, 4, 10}, {3, 5, 40},
        {4, 5, 15}, {4, 6, 30},
        {5, 6, 25}
    };

    cout << "Total locations: " << sample.num_vertices << endl;
    cout << "Critical habitats: " << sample.critical_habitats.size() << endl;
    cout << "Potential corridors: " << sample.potential_corridors.size() << endl;

    auto [cost, nodes] = sample.solve();
    cout << "Minimum corridor cost: " << cost << endl;
    cout << "Nodes in solution (including Steiner nodes): " << nodes.size() << endl;
}

/**
 * Demonstrate NP-Completeness via reduction from Vertex Cover
 *
 * The Steiner Tree problem is known to be NP-Complete. We can show this
 * via reduction from the known NP-Complete problem: Vertex Cover.
 */
void demonstrateNPCompleteness() {
    cout << "\n=== NP-Completeness Proof Sketch ===" << endl;
    cout << "Steiner Tree in Graphs is NP-Complete" << endl;
    cout << "\n1. Steiner Tree is in NP:" << endl;
    cout << "   Given a solution tree T, we can verify in polynomial time:" << endl;
    cout << "   - T connects all terminals: O(V) BFS/DFS" << endl;
    cout << "   - T has total weight ≤ k': O(E) edge sum" << endl;
    cout << "\n2. Reduction from Vertex Cover:" << endl;
    cout << "   Given graph G=(V,E) and integer k for Vertex Cover:" << endl;
    cout << "   - Create vertex v_i for each vertex in V" << endl;
    cout << "   - For each edge (u,v) in E, create terminal t_uv" << endl;
    cout << "   - Add edges: v_i to t_uv (weight 1) if v_i ∈ {u,v}" << endl;
    cout << "   - Add edges: all v_i to new root r (weight M = |E| + 1)" << endl;
    cout << "   - All terminals: {t_uv | (u,v) ∈ E} ∪ {r}" << endl;
    cout << "   - Set Steiner budget: k' = k·M + |E|" << endl;
    cout << "\n   Vertex Cover of size ≤ k exists ⟺ Steiner Tree of cost ≤ k' exists" << endl;
    cout << "\nTherefore, Steiner Tree is NP-Complete." << endl;
}

int main() {
    runExperiments();
    demonstrateNPCompleteness();
    return 0;
}
