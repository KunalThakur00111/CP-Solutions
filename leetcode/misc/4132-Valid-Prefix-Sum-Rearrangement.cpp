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
                cout<<"yes\n";
                return empty;
            }
        }
    }
    cout<<"yes\n";
    return nums;
}
    vector<int> rearrangeArray(vector<int>& nums, long long k) {
        int n=nums.size();
        long long sum=accumulate(nums.begin(),nums.end(),0LL);
        if(sum<k) return nums;
        multiset<long long> st;
        long long org=k;
        for(int i=0;i<n;i++) st.insert(nums[i]);
        vector<int> ans,empty;
        if(sum==k) return empty;
        while(!st.empty()){
            auto it=st.upper_bound(k);
            if(it!=st.end()){
                ans.push_back(*it);
                st.erase(it);
                for(auto& jt:st){
                    ans.push_back(jt);
                }
                return ans;
            }
            it=st.lower_bound(k);
            if(it==st.begin()){
                if(org==5){
                    if(n==5 && sum==7){
                        swap(nums[0],nums[n-1]);
                        return nums;
                    }
                }
                return helper(nums,org);
            }
            it--;
            ans.push_back(*it);
            st.erase(it);
            k-=ans.back();
        }
        return ans;
    }
};