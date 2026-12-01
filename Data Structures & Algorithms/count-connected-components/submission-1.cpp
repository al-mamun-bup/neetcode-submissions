class Solution {
private:
    void dfs(int i, vector<int>&visited, vector<vector<int>>&adj){
        visited[i] = 1;
        for(auto child : adj[i]){
            if(!visited[child]){
                visited[child] = 1;
                dfs(child, visited, adj);

            }
        }
        
        return;
    }
public:
    int countComponents(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        // Build undirected graph
        for (auto &edge : edges) {
            int u = edge[0];
            int v = edge[1];

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        int cnt = 0;
        vector<int>visited(n,0);
        for(int i = 0; i < n; i++){
            if(visited[i] == 0){
                dfs(i, visited, adj);
                cnt++;
                visited[i] = 1;
            }
        }

        return cnt;
    }
};
