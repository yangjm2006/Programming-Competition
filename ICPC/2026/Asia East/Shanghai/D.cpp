#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;

void solve() {
	ll n;
	cin >> n;
	if (n == 3) {
		cout << "6 15 10\n";
	} else {
		cout << "6 3 6 2 ";
		n -= 4;
		for (ll i = 1; i <= n; i++) {
			cout << "2 ";
		}
		cout << "\n";
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	ll T = 1;
	cin >> T;
	while (T--) {
		solve();
	}
	return 0;
}