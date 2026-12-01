
#include <bits/stdc++.h>
using namespace std;
#define int long long

void solve(){
    int n,m,k;
    cin>>n>>m>>k;

    vector<vector<pair<int,int>>>graph(n+1);

    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        graph[u].push_back({v,w});
    }

    vector<int>cnt(n+1,0);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    >pq;

    pq.push({0,1});

    vector<int>ans;

    while(!pq.empty() && ans.size()<k){
        auto [cost,u]=pq.top();
        pq.pop();

        if(cnt[u]==k)continue;

        cnt[u]++;

        if(u==n){
            ans.push_back(cost);
        }

        for(auto [v,w]:graph[u]){
            if(cnt[v]<k){
                pq.push({w+cost,v});
            }
        }
    }

    for(auto x:ans){
        cout<<x<<" ";
    }
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    solve();
    return 0;
}
