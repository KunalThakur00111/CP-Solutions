class Solution {
public:
long long helper(int i, int parity,auto& dp, auto& nums){
    int n=nums.size();
    if(i==n-1){
        if(parity==1){
            return nums[i];
        }
        return 1e15;
    }
    if(dp[i][parity]!=-1e18) return dp[i][parity];
    long long ans=1e18;
    if(i==0){
        ans=min(ans,nums[i]+helper(i+1,1,dp,nums));
    }
    else{
        ans=min(ans,helper(i+1,parity,dp,nums));
        ans=min(ans,nums[i]+helper(i+1,parity^1,dp,nums));
    }
    return dp[i][parity]=ans;
}
    long long minCost(vector<int>& nums) {
        int n=nums.size();
        vector<vector<long long>> dp(n,vector<long long>(2,-1e18));
        return helper(0,0,dp,nums);
    }
};