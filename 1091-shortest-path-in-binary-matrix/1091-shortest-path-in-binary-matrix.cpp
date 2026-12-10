class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();

        // Starting or ending cell is blocked
        if (grid[0][0] == 1 || grid[n-1][n-1] == 1) {
            return -1;
        }

        // 8 possible directions
        int dr[] = {-1, 1, 0, 0, -1, -1, 1, 1};
        int dc[] = {0, 0, -1, 1, -1, 1, -1, 1};

        queue<pair<int, pair<int, int>>> q;

        // row, column, path length
        q.push({1, {0, 0}});

        // Mark starting cell visited
        grid[0][0] = 1;

        while (!q.empty()) {
            auto current = q.front();
            q.pop();

            int dist = current.first;
            int r = current.second.first;
            int c = current.second.second;

            // Destination reached
            if (r == n-1 && c == n-1) {
                return dist;
            }

            // Explore all 8 directions
            for (int i = 0; i < 8; i++) {
                int nr = r + dr[i];
                int nc = c + dc[i];

                if (nr >= 0 && nr < n &&
                    nc >= 0 && nc < n &&
                    grid[nr][nc] == 0) {

                    grid[nr][nc] = 1;

                    q.push({dist + 1, {nr, nc}});
                }
            }
        }

        return -1;
    }
};