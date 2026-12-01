#include <bits/stdc++.h>
using namespace std;

void solve() {
	int mask=31;
    for (int sub=mask;;sub=(sub-1)&mask)
    {
        cout<<sub<<"\n";
        if(sub==0)break;        /* code */
    }
    
}

int main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	int testCases = 1;
	// Uncomment to read the number of test cases:
	// cin >> testCases;

	while (testCases--) {
		solve();
	}

	return 0;
}
