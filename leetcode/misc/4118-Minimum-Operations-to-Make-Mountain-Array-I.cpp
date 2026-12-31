class Solution {
public:
int helper(int i,int val,auto& dp, auto& nums){
    if(i<0) return 0;
    if(val==0) return 1e9;
    if(dp[i][val]!=-1) return dp[i][val];
    int ans=helper(i,val-1,dp,nums);
    ans=min(ans,abs(nums[i]-val)+helper(i-1,val-1,dp,nums));
    return dp[i][val]=ans;
}
int helper2(int i,int val,auto& dp, auto& nums){
    if(i>=nums.size()) return 0;
    if(val==0) return 1e9;
    if(dp[i][val]!=-1) return dp[i][val];
    int ans=helper2(i,val-1,dp,nums);
    ans=min(ans,abs(nums[i]-val)+helper2(i+1,val-1,dp,nums));
    return dp[i][val]=ans;
}
    int minOperations(vector<int>& nums) {
        int n=nums.size();
        if(n<=2) return -1;
        vector<vector<int>> dp1(n,vector<int>(2000,-1));
        vector<vector<int>> dp2(n,vector<int>(2000,-1));
        int ans=INT_MAX;
        for(int i=1;i<n-1;i++){
            for(int j=1;j<2000;j++){
                int ansL=helper(i-1,j-1,dp1,nums);
                int ansR=helper2(i+1,j-1,dp2,nums);
                ans=min(ans,ansL+ansR+abs(nums[i]-j));
            }
        }
        return ans;
    }
};