#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n,M;
    cin >> n>>M;
    vector<vector<int>> t(n + 1);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        t[u].push_back(v);
        t[v].push_back(u);
    }
    vector<int>down(n+1,1);
    function<void(int,int)>dfs=[&](int u,int p){
        for(int v:t[u]){
            if(v==p)continue;
            dfs(v,u);
            down[u]=(down[u]*(1+down[v]))%M;
        }
    };
    dfs(1,0);
    vector<int>up(n+1,0);
    function<void(int,int)>dfs2=[&](int u,int p){
        vector<int>child;
        for(int v:t[u]){
            if(v==p)continue;
            child.push_back(v);
        }
        int k=child.size();
        vector<int>pref(k+1,1),suff(k+1,1);
        for(int i=0;i<k;i++){
            pref[i+1]=(pref[i]*(1+down[child[i]]))%M;
        }
        for(int i=k-1;i>=0;i--){
            suff[i]=(suff[i+1]*(1+down[child[i]]))%M;
        }
        for(int i=0;i<k;i++){
            int v=child[i];
            up[v]=(1+up[u])%M;
            up[v]=(up[v]*pref[i])%M;
            up[v]=(up[v]*suff[i+1])%M;
            dfs2(v,u);
        }
    };
    dfs2(1,0);
    for(int i=1;i<=n;i++){
    cout << (down[i]*(1+up[i]))%M << '\n';
}

}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	solve();
	return 0;
}
