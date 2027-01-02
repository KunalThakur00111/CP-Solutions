/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
int val=0;
void reval(TreeNode* root){
    if(root==nullptr) return;
    root->val=val++;
    reval(root->left);
    reval(root->right);
}
void tree(TreeNode* root, auto& adj){
    if(root->left){
        adj[root->val].push_back(root->left->val);
        tree(root->left,adj);
    }
    if(root->right){
        adj[root->val].push_back(root->right->val);
        tree(root->right,adj);
    }
}
int helper(int node, int state, auto& adj,auto& dp){
    if(adj[node].size()==0){
        if(state!=0) return 1;
        return 0;
    }
    if(dp[node][state+1]!=-1) return dp[node][state+1];
    int ans=1e9;
    if(adj[node].size()==2){
        int x=helper(adj[node][0],1,adj,dp);
        int y=helper(adj[node][0],0,adj,dp);
        int p=helper(adj[node][0],-1,adj,dp); 
        int u=helper(adj[node][1],0,adj,dp);
        int v=helper(adj[node][1],1,adj,dp);
        int q=helper(adj[node][1],-1,adj,dp);  
        ans=min(ans,1+y+u);                     
        if(state==0){
            ans=min(ans,p+q);                 
        }
        else if(state==-1){
            ans=min(ans,min(x+q,p+v));         
        }
    }
    else{
        int x=helper(adj[node][0],1,adj,dp);
        int y=helper(adj[node][0],0,adj,dp);
        int p=helper(adj[node][0],-1,adj,dp);   

        ans=min(ans,1+y);
        if(state==0){
            ans=min(ans,p);
        }
        else if(state==-1){
            ans=min(ans,x);
        }
    }
    return dp[node][state+1]=ans;
}
    int minCameraCover(TreeNode* root) {
        reval(root);
        vector<vector<int>> adj(val+1);
        tree(root,adj);
        vector<vector<int>> dp(val+1,vector<int>(3,-1));
        return helper(0,-1,adj,dp);
    }
};