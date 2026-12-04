long long dp[100005][2][2];
int cache[100005][2][2];
int id=0;
class Solution {
public:
    long long sol(vector<int>& next,vector<int>& next2, vector<int>& pos, vector<int>& re,int boost,int curr=0,bool take=1,bool can=1){
        if(curr==next.size()) return 0;
        if(cache[curr][take][can]==id) return dp[curr][take][can];
        cache[curr][take][can]=id;
        long long ans=0;
        
        if(can && take){
            ans=max(ans,1LL*re[curr]*boost+sol(next,next2,pos,re,boost,next2[curr],false,false));
        }
        ans=max(ans,1LL*sol(next,next2,pos,re,boost,curr+1,take,can));
        ans=max(ans,1LL*re[curr]+sol(next,next2,pos,re,boost,next[curr],take,false));
        ans=max(ans,1LL*re[curr]+sol(next,next2,pos,re,boost,next2[curr],take,true));
       
        return dp[curr][take][can]=ans;
    }
    long long maxRevenue(vector<int>& pos, vector<int>& revenue, int gap, int boost) {
        id++;
        int n=pos.size();
        vector<int> next(n,n);
        vector<int> next2(n,n);
        for(int i=0; i<n; i++){
            next[i]=lower_bound(pos.begin(),pos.end(),pos[i]+gap)-pos.begin();
            next2[i]=lower_bound(pos.begin(),pos.end(),pos[i]+2*gap)-pos.begin();
        }

        return sol(next,next2,pos,revenue,boost);
    }
};
