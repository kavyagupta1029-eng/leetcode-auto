
class Solution {
public:
    int dfs(int node, int parent,
            vector<vector<pair<int, int>>>& adj) {

        int changes = 0;

        for (auto [neighbour, cost] : adj[node]) {

            // Don't go back to parent
            if (neighbour == parent) {
                continue;
            }

            // Count if road needs reversing
            changes += cost;

            // Explore next city
            changes += dfs(neighbour, node, adj);
        }

        return changes;
    }

    int minReorder(int n, vector<vector<int>>& connections) {

        vector<vector<pair<int, int>>> adj(n);

        // Build graph
        for (auto& road : connections) {
            int a = road[0];
            int b = road[1];

            adj[a].push_back({b, 1});
            adj[b].push_back({a, 0});
        }

        return dfs(0, -1, adj);
    }
};
