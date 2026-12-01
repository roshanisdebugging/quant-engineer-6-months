#include <bits/stdc++.h>
using namespace std;
#define int long long 

void solve(){
    int n;
    cin>>n;
    vector<vector<int>>tree(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    int maxiD=-1e9;
    int node=0;
    function<void(int,int,int)>dfs=[&](int u,int p,int d){
        if(maxiD<d){
            maxiD=d;
            node=u;
        }
        for(int v:tree[u]){
            if(v==p)continue;
            dfs(v,u,d+1);
        }
    };
    dfs(1,0,0);
    maxiD=-1e9;
    dfs(node,0,0);
    cout<<maxiD<<"\n";

}
void solve2(){
    int n;
    cin>>n;
    vector<vector<int>>tree(n+1);
    for(int i=0;i<n-1;i++){
        int u,v;
        cin>>u>>v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    vector<pair<int,int>>dp;
    vector<int>ans(n+1);
    function<pair<int,int>(int,int)>dfs=[&](int u,int p){
        int len=1;
        for(int v:tree[u]){
            if(v==p)continue;
            len=max(dfs(v,u),len)+1;
        }
        ans[u]=len;
        return len;
    };
    sort(ans.end(),ans.begin());
    cout<<ans[0]<<"\n";
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}