class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int, int>>> adj(n + 1);

        for(int i = 0; i < times.size(); i++){
            adj[times[i][0]].push_back({times[i][1], times[i][2]});
        }

        vector<int> val(n + 1, INT_MAX);
        unordered_set<int> visited; 
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({0, k});
        val[k] = 0;
        while(!pq.empty()){
            pair<int, int> curr = pq.top();
            pq.pop();
            visited.insert(curr.second);
            for(auto node: adj[curr.second]){
                if(visited.find(node.first) == visited.end()){
                    if(val[node.first] > val[curr.second] + node.second){
                        val[node.first] = val[curr.second] + node.second;
                        pq.push({val[node.first], node.first});
                    }
                }
            }
        }

        if(visited.size() < n) return -1;

        int ans = 0;
        for(int i = 1; i <= n; i ++){
            ans = max(ans, val[i]);
        }
        
        return ans;
    }
};
