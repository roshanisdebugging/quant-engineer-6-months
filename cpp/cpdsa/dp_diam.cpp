#include<bits/stdc++.h>
using namespace std;
#define int long long 
const int MOD=1e9+7;

void solve(){
    int n;
    cin>>n;
    vector<vector<int>>t(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    int diam=0;
    function<int(int,int)>dfs=[&](int u,int p){
        int best1=0;int best2=0;
        for(int v:t[u]){
            if(v==p)continue;
            int g=dfs(v,u)+1;
            if(g>best1){
                best2=best1;
                best1=g;
            }else if(g>best2){
                best2=g;
            }
        }
        diam=max(diam,best1+best2);
        return best1;
    };
    dfs(1,0);
    cout<<diam<<"\n";
}

void independent_set(){
    int n;
    cin>>n;
    vector<vector<int>>t(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    vector<vector<int>>dp(n+1,vector<int>(2,0));
    function<void(int,int)> dfs = [&](int u,int p) {
    // initialize both dp states

        dp[u][0]=1;
        dp[u][1]=1;
      
    for(int v : t[u]) {
        if(v == p) continue;

        dfs(v,u);
        dp[u][0]=(dp[u][0]*(dp[v][1]+dp[v][0])%MOD)%MOD;
        dp[u][1]=(dp[u][1]*dp[v][0])%MOD;
        // update dp[u][0]
        // update dp[u][1]
        
    }
};
dfs(1,0);
int ans=(dp[1][0]+dp[1][1])%MOD;
cout<<ans<<"\n";
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    independent_set();
    return 0;
}