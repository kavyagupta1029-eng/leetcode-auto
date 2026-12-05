class Solution {
public:
    int findJudge(int n, vector<vector<int>>& trust) {
        vector<int> indegree(n + 1, 0);
        vector<int> outdegree(n + 1, 0);

        // Count trust relationships
        for (auto edge : trust) {
            int a = edge[0];
            int b = edge[1];

            outdegree[a]++;
            indegree[b]++;
        }

        // Find the judge
        for (int i = 1; i <= n; i++) {
            if (indegree[i] == n - 1 && outdegree[i] == 0) {
                return i;
            }
        }

        return -1;
    }
};