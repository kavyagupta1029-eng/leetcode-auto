
class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        // Already connected: this cable is extra
        if (pa == pb) {
            return false;
        }

        // Union by size
        if (size[pa] < size[pb]) {
            swap(pa, pb);
        }

        parent[pb] = pa;
        size[pa] += size[pb];

        return true;
    }

    int makeConnected(int n, vector<vector<int>>& connections) {

        // Not enough cables
        if (connections.size() < n - 1) {
            return -1;
        }

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        int components = n;

        for (auto& edge : connections) {
            int u = edge[0];
            int v = edge[1];

            if (unite(u, v)) {
                components--;
            }
        }

        return components - 1;
    }
};
