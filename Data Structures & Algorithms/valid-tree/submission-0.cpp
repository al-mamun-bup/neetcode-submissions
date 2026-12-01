class Solution {
public:
    bool validTree(int n, vector<vector<int>>& edges) {
        // A tree must have exactly n-1 edges
        if (edges.size() != n - 1) {
            return false;
        }

        vector<vector<int>> adj(n);
        // Build undirected graph
        for (auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> visited(n, 0);
        queue<int> q;

        q.push(0);
        visited[0] = 1;

        int count = 1;

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            for (auto neighbor : adj[node]) {

                if (!visited[neighbor]) {
                    visited[neighbor] = 1;
                    count++;
                    q.push(neighbor);
                }
            }
        }

        return count == n;
    }
};
