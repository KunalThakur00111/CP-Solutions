class Solution {
public:
int helper(int l, int r, int diff, vector<vector<vector<int>>>& dp, vector<int>& nums){
    if(l>r){
        if(diff!=0){
            return -1e5;
        }
        return 0;
    }
    if(l==r){
        if(diff!=0){
            return -1e5;
        }
        return 1;
    }
    if(dp[l][r][diff+1000]!=-1) return dp[l][r][diff+1000];
    int ans=2+helper(l+1,r-1,diff+nums[l]-nums[r],dp,nums);
    ans=max(ans,helper(l,r-1,diff,dp,nums));
    ans=max(ans,helper(l+1,r,diff,dp,nums));
    return dp[l][r][diff+1000]=ans;
}
    int longestMirrorSubsequence(vector<int>& nums) {
        int n=nums.size();
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(2001,-1)));
        return helper(0,n-1,0,dp,nums);
    }
};