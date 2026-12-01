class Solution {
public:
    int coinChange(vector<int>& coins, int amount) {
        int n = coins.size();

        const int INF = 1e9;

        vector<vector<int>> dp(n, vector<int>(amount + 1, INF));

        // Base case: only coins[0] are available
        for (int t = 0; t <= amount; t++) {
            if (t % coins[0] == 0) {
                dp[0][t] = t / coins[0];
            }
        }

        // Build the remaining DP table
        for (int indx = 1; indx < n; indx++) {
            for (int t = 0; t <= amount; t++) {

                // Not take current coin
                int notTake = dp[indx - 1][t];

                // Take current coin (unlimited supply)
                int take = INF;

                if (coins[indx] <= t) {
                    take = 1 + dp[indx][t - coins[indx]];
                }

                dp[indx][t] = min(take, notTake);
            }
        }

        int ans = dp[n - 1][amount];

        return ans >= INF ? -1 : ans;

    }
};
