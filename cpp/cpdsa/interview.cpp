#include <bits/stdc++.h>
using namespace std;

#define int long long
#define endl '\n'
void solve() {
    int n,m,a,b,c;
    cin>>n>>m>>a>>b>>c;
    vector<int>wt(m);
    for(auto &x:wt)cin>>x;
    sort(wt.begin(),wt.end());
    vector<vector<pair<int,int>>>graph(n+1);

    for(int i=0;i<m;i++){
        int u,v;
        cin>>u>>v;
        graph[u].push_back({v,i});
        graph[v].push_back({u,i});
    }

    auto bfs=[&](int s){
        vector<int>dist(n+1,-1);
        queue<int>q;
        q.push(s);
        dist[s]=0;                      
        while(!q.empty()){
            int u=q.front();
            q.pop();   
            for(auto [v,id]:graph[u]){
                if(dist[v]==-1){
                    dist[v]=dist[u]+1;
                    q.push(v);
                }
            }
        }
        return dist;
    };

    vector<int>da=bfs(a);
    vector<int>db=bfs(b);
    vector<int>dc=bfs(c);
    vector<int>pre(m+1,0);
    for(int i=0;i<m;i++){
       pre[i+1]=pre[i]+wt[i];
    }
    int ans=1e18;
    for(int i=1;i<=n;i++){
        int x=da[i]+db[i]+dc[i];
        if(x>m)continue;
        ans=min(ans,pre[db[i]]+pre[x]);
    }
    cout<<ans<<"\n";
    
    
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
