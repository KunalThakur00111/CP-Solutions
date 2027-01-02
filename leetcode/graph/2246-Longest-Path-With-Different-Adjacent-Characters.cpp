class Solution {
public:
int ans=0;
int helper(int node, auto& adj, string& s,auto& vis){
    vis[node]=1;
    vector<int> child;
    int maxi=1;
    for(auto& c: adj[node]){
        if(!vis[c]){
            int x=helper(c,adj,s,vis);
            if(s[node]!=s[c]){
                maxi=max(maxi,x+1);
                child.push_back(x);
            }
        }
    }
    sort(child.rbegin(),child.rend());
    if(child.size()>=2){
        ans=max(ans,child[0]+child[1]+1);
    }
    ans=max(ans,maxi);
    return maxi;
}
    int longestPath(vector<int>& parent, string s) {
        int n=s.size();
        vector<vector<int>> adj(n);
        for(int i=1;i<n;i++){
            adj[i].push_back(parent[i]);
            adj[parent[i]].push_back(i);
        }
        vector<int> vis(n);
        helper(0,adj,s,vis);
        return ans;
    }
};