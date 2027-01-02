class Solution {
public:
void dfs1(int node, auto& dp, auto& adj,auto& vis,auto& mp){
    vis[node]=1;
    for(auto& c: adj[node]){
        if(!vis[c]){
            if(!mp.count({node,c})){
                dp[0]++;
            }
            dfs1(c,dp,adj,vis,mp);
        }
    }
}
void dfs2(int node,auto& dp, auto& adj, auto& vis,auto& mp){
    vis[node]=1;
    for(auto& c: adj[node]){
        if(!vis[c]){
            if(mp.count({node,c})){
                dp[c]=dp[node]+1;
            }
            else{
                dp[c]=dp[node]-1;
            }
            dfs2(c,dp,adj,vis,mp);
        }
    }
}
    vector<int> minEdgeReversals(int n, vector<vector<int>>& edges) {
        vector<vector<int>> adj(n);
        map<pair<int,int>,bool> mp;
        for(auto& it: edges){
            adj[it[0]].push_back(it[1]);
            adj[it[1]].push_back(it[0]);
            mp[{it[0],it[1]}]=true;
        }
        vector<int> dp(n),vis(n);
        dfs1(0,dp,adj,vis,mp);
        for(int i=0;i<n;i++) vis[i]=0;
        dfs2(0,dp,adj,vis,mp);
        return dp;
    }
};