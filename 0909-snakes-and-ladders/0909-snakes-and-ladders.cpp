
class Solution {
public:
    int snakesAndLadders(vector<vector<int>>& board) {
        int n = board.size();
        int target = n * n;

        vector<int> dist(target + 1, -1);
        queue<int> q;

        q.push(1);
        dist[1] = 0;

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            if (curr == target) {
                return dist[curr];
            }

            // Try all 6 dice outcomes
            for (int dice = 1; dice <= 6; dice++) {
                int next = curr + dice;

                if (next > target) {
                    break;
                }

                // Convert square number to row and column
                int r = (next - 1) / n;
                int c = (next - 1) % n;

                // Reverse direction in alternate rows
                if (r % 2 == 1) {
                    c = n - 1 - c;
                }

                // Convert bottom-based row to actual row
                r = n - 1 - r;

                // Check snake or ladder
                if (board[r][c] != -1) {
                    next = board[r][c];
                }

                // Visit only once
                if (dist[next] == -1) {
                    dist[next] = dist[curr] + 1;
                    q.push(next);
                }
            }
        }

        return -1;
    }
};
