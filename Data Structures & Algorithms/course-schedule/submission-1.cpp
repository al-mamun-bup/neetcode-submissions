class Solution {
public:
    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        int n = prerequisites.size();
        int m = prerequisites[0].size();
        vector<vector<int>>adj(numCourses);
        vector<int>indegree(numCourses);
        
        for(auto pre : prerequisites){
            adj[pre[1]].push_back(pre[0]);
            indegree[pre[0]]++;    
        }

        queue<int>q;
        for(int i = 0 ; i < numCourses; i++){
            if(indegree[i]==0){
                q.push(i);
            }
        }

        int cnt = 0;
        while(!q.empty()){
            int node = q.front();
            q.pop();
            cnt++;
            for(auto it : adj[node]){
                indegree[it]--;
                if(indegree[it] == 0){
                    q.push(it);
                }
            }
        }

        return cnt == numCourses;
    }
};
