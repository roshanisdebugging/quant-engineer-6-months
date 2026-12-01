
#include <bits/stdc++.h>
using namespace std;

#define int long long
#define pii pair<int,int>

void solve(){
    int n,m,k;
    cin>>n>>m>>k;

    vector<tuple<int,int,int>> edges;
    for(int i=0;i<m;i++){
        int u,v,w;
        cin>>u>>v>>w;
        edges.push_back({w,u,v});
    }

    sort(edges.begin(),edges.end());
    
    vector<vector<pii>> graph(n+1);
    vector<int> nodes;

    for(int i=0;i<k;i++){
        auto [w,u,v]=edges[i];

        graph[u].push_back({v,w});
        graph[v].push_back({u,w});

        nodes.push_back(u);
        nodes.push_back(v);
    }

    sort(nodes.begin(),nodes.end());
    nodes.erase(unique(nodes.begin(),nodes.end()),nodes.end());

    vector<int> ans;

    auto dijkstra = [&](int src){
        vector<int> dist(n+1,1e18);

        priority_queue<pii,vector<pii>,greater<pii>> pq;

        dist[src]=0;
        pq.push({0,src});

        while(!pq.empty()){
            auto [cost,u]=pq.top();
            pq.pop();

            if(cost!=dist[u]) continue;

            for(auto [v,w]:graph[u]){
                if(dist[v]>cost+w){
                    dist[v]=cost+w;
                    pq.push({dist[v],v});
                }
            }
        }

        return dist;
    };

    for(int i=0;i<(int)nodes.size();i++){
        int src=nodes[i];

        vector<int> dist=dijkstra(src);

        // Only collect pairs where j > i
        for(int j=i+1;j<(int)nodes.size();j++){
            int target=nodes[j];

            if(dist[target]!=1e18){
                ans.push_back(dist[target]);
            }
        }
    }

    sort(ans.begin(),ans.end());

    cout<<ans[k-1]<<"\n";
}

int32_t main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();
    return 0;
}
