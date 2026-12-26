class Solution {
public:
    vector<int> balancedSplits(string s, vector<string>& q) {
        int n=s.size();
        set<string> st;
        for(char ch='a';ch<='z';ch++){
            for(char c=ch;c<='z';c++){
                string str=string(1,ch)+c;
                st.insert(str);
            }
        }
        unordered_map<char,int> left,total;
        for(int i=n-1;i>=0;i--){
            total[s[i]]++;
        }
        unordered_map<string,int> mp;
        for(int i=0;i<n-1;i++){
            left[s[i]]++;
            if(left[s[i]]!=1 && left[s[i]]!=total[s[i]]) continue;
            for(auto& str: st){
                int l=0,r=0;
                for(char ch=str[0];ch<=str[1];ch++){
                    if(left[ch]>0) l++;
                    if((total[ch]-left[ch])>0) r++;
                }
                if(l==r && !mp.count(str)) mp[str]=i;
            }
        }
        vector<int> ans(q.size(),-1);
        for(int i=0;i<q.size();i++){
            if(mp.count(q[i])){
                ans[i]=mp[q[i]];
            }
        }
        return ans;
    }
};