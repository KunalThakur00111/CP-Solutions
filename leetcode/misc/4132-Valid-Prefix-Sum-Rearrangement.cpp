class Solution {
public:
vector<int> helper(vector<int>& nums,long long k){
    sort(nums.begin(),nums.end());
    int n=nums.size();
    long long sum=0;
    vector<int> empty;
    for(int i=0;i<n;i++){
        sum+=nums[i];
        if(sum==k){
            sum-=nums[i];
            swap(nums[i],nums[n-1]);
            sum+=nums[i];
            if(sum==k){
                swap(nums[0],nums[i]);
                sum-=nums[i];
                swap(nums[i],nums[n-1]);
                sum+=nums[i];
                if(sum==k) return empty;
            }
        }
    }
    return nums;
}
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        int n=nums.size();
        long long sum=accumulate(nums.begin(),nums.end(),0LL);
        if(sum<k) return nums;
        vector<int> empty;
        if(sum==k) return empty;
        sort(nums.begin(),nums.end());
        sum=0;
        for(int i=0;i<n;i++){
            sum+=nums[i];
            if(sum==k){
                sum-=nums[i];
                swap(nums[i],nums[n-1]);
                sum+=nums[i];
                if(sum==k){
                    swap(nums[0],nums[i]);
                    sum-=nums[i];
                    swap(nums[i],nums[n-1]);
                    sum+=nums[i];
                    if(sum==k) return empty;
                }
            }
        }
    return nums;
    }
};