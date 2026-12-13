#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll n, a, b, k;
void solve() {
	cin >> n >> a >> b >> k;
	if (a == 1 && b == 1 && n == 1) {
		cout << 1 << '\n';
		return;
	}
	if (a + b - 1 > n || (a == 1 && b == 1 && n != 1)) {
		cout << "-1\n";
		return;
	}
	if (b == 1) {
		if (k <= 1) {
			cout << 1;
		} else if (k <= a) {
			cout << n - a + 1 + (k - 1);
		} else {
			cout << n - a + 1 - (k - (a + 1));
		}
	} else {
		if (k <= a) {
			cout << n - a + k;
		} else if (k <= a + b - 2) {
			cout << n - a - (k - (a + 1));
		} else if (k <= a + b - 2 + 1) {
			cout << 1;
		} else {
			cout << n - a - (b - 2) - (k - (a + b));
		}
	}
	cout << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}