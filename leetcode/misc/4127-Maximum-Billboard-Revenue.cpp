class Solution {
public:
long long helper(int i,int state,auto& dp,auto& st,auto& pos,auto& rev,auto& mp,int& gap,int& boost){
    if(i>=pos.size()) return 0;
    if(dp[i][state]!=-1) return dp[i][state];

    long long ans=helper(i+1,state,dp,st,pos,rev,mp,gap,boost);      

    auto it=st.lower_bound(pos[i]+gap);
    auto it2=st.lower_bound(pos[i]+2*gap);
    long long bst=1LL*rev[i]*boost;

    if(state==0){                                                  
        if(it2==st.end()) ans=max(ans,bst);
        else ans=max(ans,bst+helper(mp[*it2],2,dp,st,pos,rev,mp,gap,boost));
    }

    if(it==st.end()){                                               
        ans=max(ans,(long long)rev[i]);
        return dp[i][state]=ans;
    }

    if(state==2){                                                   
        ans=max(ans,rev[i]+helper(mp[*it],2,dp,st,pos,rev,mp,gap,boost));
    }
    else{                                                            
        ans=max(ans,rev[i]+helper(mp[*it],1,dp,st,pos,rev,mp,gap,boost));
        if(it2!=st.end()) ans=max(ans,rev[i]+helper(mp[*it2],0,dp,st,pos,rev,mp,gap,boost));
    }
    return dp[i][state]=ans;
}
    long long maxRevenue(vector<int>& positions, vector<int>& revenue, int gap, int boost) {
        int n=revenue.size();
        set<int> st;
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            st.insert(positions[i]);
            mp[positions[i]]=i;
        }
        vector<vector<long long>> dp(n,vector<long long>(3,-1));
        return helper(0,0,dp,st,positions,revenue,mp,gap,boost);
    }
};