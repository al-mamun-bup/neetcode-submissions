
class Solution {
private:
    int dirx[4] = {-1, 1, 0, 0};
    int diry[4] = {0, 0, -1, 1};

    void bfs(vector<vector<int>>& heights,
             vector<vector<int>>& visited,
             queue<pair<int,int>>& q) {

        int n = heights.size();
        int m = heights[0].size();

        while(!q.empty()) {
            auto [x, y] = q.front();
            q.pop();

            for(int k = 0; k < 4; k++) {
                int nx = x + dirx[k];
                int ny = y + diry[k];

                // Boundary check
                if(nx < 0 || ny < 0 || nx >= n || ny >= m) {
                    continue;
                }

                // Already visited
                if(visited[nx][ny]) {
                    continue;
                }

                // Reverse water flow condition
                if(heights[nx][ny] >= heights[x][y]) {
                    visited[nx][ny] = 1;
                    q.push({nx, ny});
                }
            }
        }
    }

public:
    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {

        int n = heights.size();
        int m = heights[0].size();

        vector<vector<int>> pacific(n, vector<int>(m, 0));
        vector<vector<int>> atlantic(n, vector<int>(m, 0));

        queue<pair<int,int>> q1, q2;

        // Pacific: top row and left column
        for(int i = 0; i < n; i++) {
            pacific[i][0] = 1;
            q1.push({i, 0});
        }

        for(int j = 0; j < m; j++) {
            if(!pacific[0][j]) {
                pacific[0][j] = 1;
                q1.push({0, j});
            }
        }

        // Atlantic: bottom row and right column
        for(int i = 0; i < n; i++) {
            atlantic[i][m-1] = 1;
            q2.push({i, m-1});
        }

        for(int j = 0; j < m; j++) {
            if(!atlantic[n-1][j]) {
                atlantic[n-1][j] = 1;
                q2.push({n-1, j});
            }
        }

        // Run BFS for both oceans
        bfs(heights, pacific, q1);
        bfs(heights, atlantic, q2);

        vector<vector<int>> ans;

        // Find cells reachable by both oceans
        for(int i = 0; i < n; i++) {
            for(int j = 0; j < m; j++) {
                if(pacific[i][j] && atlantic[i][j]) {
                    ans.push_back({i, j});
                }
            }
        }

        return ans;
    }
};
