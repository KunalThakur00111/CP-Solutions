class Solution {
public:
int helper(int i,int prev,int state,auto& dp, auto& nums){
    if(i>=nums.size()){
        if(state!=3) return 1e9;
        return 0;
    }
    if(dp[i][prev+1][state]!=-1) return dp[i][prev+1][state];
    int ans=1+helper(i+1,prev,state,dp,nums);
    if(state==0){
        ans=min(ans,helper(i+1,i,1,dp,nums));
    }
    if(state==1){
        if(nums[i]>nums[prev]){
            ans=min(ans,helper(i+1,i,2,dp,nums));
        }
    }
    if(state==2){
        if(nums[i]>nums[prev]){
            ans=min(ans,helper(i+1,i,2,dp,nums));
        }
        if(nums[i]<nums[prev]){
            ans=min(ans,helper(i+1,i,3,dp,nums));
        }
    }
    if(state==3){
        if(nums[prev]>nums[i]){
            ans=min(ans,helper(i+1,i,3,dp,nums));
        }
    }
    return dp[i][prev+1][state]=ans;

}
    int minimumMountainRemovals(vector<int>& nums) {
        int n=nums.size();
        vector<vector<array<int,4>>> dp(
            n, vector<array<int,4>>(n+1, array<int,4>{-1,-1,-1,-1})
        );
        return helper(0,-1,0,dp,nums);
    }
};