
class Solution {
public:
    vector<int> parent;

    // Find the ultimate parent
    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    // Join two groups
    bool unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        // Already in the same group
        if (pa == pb) {
            return false;
        }

        parent[pa] = pb;
        return true;
    }

    vector<int> findRedundantConnection(
        vector<vector<int>>& edges) {

        int n = edges.size();

        parent.resize(n + 1);

        // Initially every node is its own parent
        for (int i = 1; i <= n; i++) {
            parent[i] = i;
        }

        for (auto& edge : edges) {
            int u = edge[0];
            int v = edge[1];

            // If union fails, this edge creates a cycle
            if (!unite(u, v)) {
                return edge;
            }
        }

        return {};
    }
};
