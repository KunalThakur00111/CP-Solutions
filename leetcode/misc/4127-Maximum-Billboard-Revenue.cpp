class Solution {
public:
long long helper(int i, int br,int brr,auto& dp, auto& st,auto& pos,auto& rev,auto& mp,int& gap, int& boost){
    if(i>=pos.size()) return 0;
    if(dp[i][br][brr]!=-1) return dp[i][br][brr];
    
    long long ans=helper(i+1,br,brr,dp,st,pos,rev,mp,gap,boost);

    auto it=st.lower_bound(pos[i]+gap);
    auto it2=st.lower_bound(pos[i]+2*gap);
    long long bst=1LL*rev[i]*boost;

    if(br==0 && brr==0){                         
        if(it2==st.end()){
            ans=max(ans,bst);
        }
        else{
            ans=max(ans,bst+helper(mp[*it2],1,1,dp,st,pos,rev,mp,gap,boost));
        }
    }

    if(it==st.end()){
        if(br==1 && brr==0){
            ans=max(ans,bst);
        }
        ans=max(ans,(long long)rev[i]);
        return dp[i][br][brr]=ans;
    }

    if(br==1 && brr==1){                          
        ans=max(ans,rev[i]+helper(mp[*it],1,1,dp,st,pos,rev,mp,gap,boost));
    }
    else{                                        
        ans=max(ans,rev[i]+helper(mp[*it],0,1,dp,st,pos,rev,mp,gap,boost));      
        if(it2!=st.end()){
            ans=max(ans,rev[i]+helper(mp[*it2],1,0,dp,st,pos,rev,mp,gap,boost)); 
        }
    }

    if(br==1 && brr==0){
        if(it2!=st.end()){
            ans=max(ans,bst+helper(mp[*it2],1,1,dp,st,pos,rev,mp,gap,boost));
        }
        else{
            ans=max(ans,bst);
        }
    }
    return dp[i][br][brr]=ans;
}
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=revenue.size();;
        set<int> st;
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            st.insert(positions[i]);
            mp[positions[i]]=i;
        }
        vector<vector<vector<long long>>> dp(n,vector<vector<long long>>(2,vector<long long>(2,-1)));
        return helper(0,0,0,dp,st,positions,revenue,mp,gap,boost);
    }
};