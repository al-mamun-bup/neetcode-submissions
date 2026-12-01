class Solution {
public:
    unordered_set<string>visited;
    vector<int>dp;
    bool solve(int indx, string s){
        if(indx == s.size()) return true;

        if(dp[indx] != -1) return dp[indx];

        string word = "";
        for(int i = indx; i < s.size(); i++){
            word += s[i];

            if(visited.count(word)){
                if(solve(i+1, s)){
                    return dp[indx] = true;
                }
            }
        }

        return dp[indx] = false;
    }
    bool wordBreak(string s, vector<string>& wordDict) {
        for(auto str : wordDict){
            visited.insert(str);
        }

        dp.assign(s.size(), -1);

        return solve(0, s);
    }
};
