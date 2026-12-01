
class Solution {
private:
    // BFS to visit all connected land cells belonging to one island
    void bfs(int row, int col,
             vector<vector<int>>& vis,
             vector<vector<char>>& grid) {

        // Queue stores the coordinates (row, column) of cells to visit
        queue<pair<int, int>> q;

        // Start BFS from the current land cell
        q.push({row, col});

        // Mark the starting cell as visited immediately
        vis[row][col] = 1;

        // These arrays represent 4 possible directions:
        // Down, Up, Right, Left
        vector<int> dirx = {1, -1, 0, 0};
        vector<int> diry = {0, 0, 1, -1};

        // Continue BFS until there are no more cells to explore
        while (!q.empty()) {

            // Get the front cell from the queue
            int nrow = q.front().first;
            int ncol = q.front().second;

            // Remove the current cell from the queue
            q.pop();

            // Explore all 4 neighboring directions
            for (int i = 0; i < 4; i++) {

                // Calculate the neighboring cell coordinates
                int r = nrow + dirx[i];
                int c = ncol + diry[i];

                // Check whether the neighboring cell:
                // 1. Is inside the grid boundaries
                // 2. Has not been visited before
                // 3. Is land ('1'), not water ('0')
                if (r >= 0 && r < grid.size() &&
                    c >= 0 && c < grid[0].size() &&
                    vis[r][c] == 0 &&
                    grid[r][c] == '1') {

                    // Add the valid neighboring land cell to the queue
                    q.push({r, c});

                    // Mark it visited immediately to avoid duplicate visits
                    vis[r][c] = 1;
                }
            }
        }
    }

public:
    int numIslands(vector<vector<char>>& grid) {

        // Handle an empty grid to avoid accessing grid[0]
        if (grid.empty() || grid[0].empty()) {
            return 0;
        }

        // Get the number of rows and columns
        int row = grid.size();
        int col = grid[0].size();

        // Visited matrix:
        // 0 = Not visited
        // 1 = Already visited
        vector<vector<int>> vis(row, vector<int>(col, 0));

        // Counts the total number of islands
        int count = 0;

        // Traverse every cell in the grid
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {

                // If we find an unvisited land cell,
                // we have discovered a new island
                if (grid[i][j] == '1' && vis[i][j] == 0) {

                    // Increase island count
                    count++;

                    // Visit all connected land cells of this island
                    bfs(i, j, vis, grid);
                }
            }
        }

        // Return the total number of islands
        return count;
    }
};
