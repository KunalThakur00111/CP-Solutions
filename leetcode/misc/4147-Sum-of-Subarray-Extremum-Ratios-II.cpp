class Solution {
public:
double helper(int left, int right, vector<int>& nums,vector<double>& prefix1,vector<double>& prefix2,vector<double>& prefix3){
    if(left==right){
        return 1.0;
    }
    int mid=(left+right)/2;
    double total=helper(left,mid,nums,prefix1,prefix2,prefix3)+helper(mid+1,right,nums,prefix1,prefix2,prefix3);
    prefix1[mid]=prefix2[mid]=prefix3[mid]=0;
    prefix1[mid+1]=nums[mid+1];
    prefix2[mid+1]=(double)1/nums[mid+1];
    prefix3[mid+1]=1;
    double mx=nums[mid+1];
    double mn=nums[mid+1];
    for(int i=mid+2;i<=right;i++){
        mx=max(mx,(double)nums[i]);
        mn=min(mn,(double)nums[i]);
        prefix3[i]=prefix3[i-1]+mx/mn;
        prefix1[i]=prefix1[i-1]+mx;
        prefix2[i]=prefix2[i-1]+(double)1/mn;
    }
    int maxptr=mid+1;
    int minptr=mid+1;
    double leftmax=nums[mid];
    double leftmin=nums[mid];
    for(int i=mid;i>=left;i--){
        leftmax=max((double)nums[i],leftmax);
        leftmin=min((double)nums[i],leftmin);
        while(maxptr<=right && nums[maxptr]<=leftmax){
            maxptr++;
        }
        while(minptr<=right && nums[minptr]>=leftmin){
            minptr++;
        }
        int p1=min(maxptr,minptr);
        int p2=max(maxptr,minptr);
        total+=(double)(leftmax/leftmin)*(p1-mid-1);
        if(maxptr>minptr){
            total+=(prefix2[p2-1]-prefix2[p1-1])*leftmax;
        }
        else{
            total+=(prefix1[p2-1]-prefix1[p1-1])/leftmin;
        }

        total+=prefix3[right]-prefix3[p2-1];
    }
    return total;

}
    double extremumRatioSum(vector<int>& nums) {
        int n=nums.size();
        vector<double> prefix1(n+1);// fixed min , variable max
        vector<double> prefix2(n+1); // fixed max, variable min
        vector<double> prefix3(n+1); // both variable
        return helper(0,n-1,nums,prefix1,prefix2,prefix3);
    }
};