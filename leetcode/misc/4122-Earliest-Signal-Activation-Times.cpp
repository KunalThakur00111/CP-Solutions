class Solution {
public:
    vector<long long> earliestActivationTimes(int n, vector<vector<int>>& edges, vector<int>& req) {
        vector<vector<pair<int,int>>> adj(n);
        for(auto it: edges){
            adj[it[0]].push_back({it[1],it[2]});
        }
        // sum, delay, tem,
        priority_queue<tuple<long long,int,int>,vector<tuple<long long,int,int>>,greater<tuple<long long,int,int>>> pq;
        for(auto& it: adj[0]){
            pq.push({it.second,0,it.first});
        }
        vector<long long> ans(n,-1);
        vector<int> cnt(n);
        vector<long long> maxi(n);
        ans[0]=0;
        while(!pq.empty()){
            auto it=pq.top();
            long long sum=get<0>(it);
            int u=get<1>(it);
            int v=get<2>(it);
            pq.pop();
            if(ans[v]!=-1) continue;
            if(cnt[v]==req[v]) continue;
            maxi[v]=max(maxi[v],sum);
            cnt[v]++;
            if(cnt[v]==req[v]){
                ans[v]=maxi[v];
                for(auto& it: adj[v]){
                    pq.push({maxi[v]+it.second,v,it.first});
                }
            }
        }
        ans[0]=0;
        return ans;
    }
};