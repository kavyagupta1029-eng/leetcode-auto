
class Solution {
public:
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] == x) {
            return x;
        }

        return parent[x] = find(parent[x]);
    }

    void unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);

        if (pa == pb) return;

        // Union by size
        if (size[pa] < size[pb]) {
            swap(pa, pb);
        }

        parent[pb] = pa;
        size[pa] += size[pb];
    }

    vector<vector<string>> accountsMerge(
        vector<vector<string>>& accounts) {

        int n = accounts.size();

        parent.resize(n);
        size.assign(n, 1);

        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        // Email -> Account index
        unordered_map<string, int> emailMap;

        // Step 1: Connect accounts sharing emails
        for (int i = 0; i < n; i++) {

            for (int j = 1; j < accounts[i].size(); j++) {

                string email = accounts[i][j];

                if (emailMap.find(email) == emailMap.end()) {
                    emailMap[email] = i;
                }
                else {
                    unite(i, emailMap[email]);
                }
            }
        }

        // Step 2: Collect emails by parent account
        unordered_map<int, vector<string>> mergedEmails;

        for (auto& it : emailMap) {
            string email = it.first;
            int account = find(it.second);

            mergedEmails[account].push_back(email);
        }

        // Step 3: Build final answer
        vector<vector<string>> ans;

        for (auto& it : mergedEmails) {

            int account = it.first;
            vector<string>& emails = it.second;

            sort(emails.begin(), emails.end());

            vector<string> temp;

            temp.push_back(accounts[account][0]);

            for (string& email : emails) {
                temp.push_back(email);
            }

            ans.push_back(temp);
        }

        return ans;
    }
};
