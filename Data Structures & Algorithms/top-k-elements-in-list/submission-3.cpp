class Solution {
public:
    vector<int> topKFrequent(vector<int>& nums, int k) {
        unordered_map<int,int>mp;
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>>pq;
        
        for(auto it : nums){
            mp[it]++;
        }

        for(auto it : mp){
            pq.push({it.second,it.first});
            if(pq.size() > k){
                pq.pop();
            }
        }

        vector<int>ans;
        for(int i = 0; i < k; i++){
            ans.push_back(pq.top().second);
            pq.pop();
        }

        return ans;
    }

};
