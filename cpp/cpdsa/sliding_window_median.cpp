#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

#define int long long

using ordered_set=tree<
 pair<int,int>,
 null_type,
 less<pair<int,int>>,
 rb_tree_tag,
 tree_order_statistics_node_update
>;

void solve() {
    int n, k;
    cin >> n >> k;

    vector<int> a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i];
    }

    ordered_set s;

    for(int i = 0; i < k; i++){
        s.insert({a[i], i});
    }

    int start = 0;
    vector<int> ans;

    for(int i = k; i < n; i++){
        ans.push_back(s.find_by_order((k-1)/2)->first);

        s.erase({a[start], start});
        start++;

        s.insert({a[i], i});
    }

    // Last window
    ans.push_back(s.find_by_order((k-1)/2)->first);

    for(int i = 0; i < ans.size(); i++){
        cout << ans[i] << " ";
    }
    cout << "\n";
}

int32_t main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    solve();

    return 0;
}