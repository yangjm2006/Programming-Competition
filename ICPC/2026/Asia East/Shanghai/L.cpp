#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;

ll check(ll x) {
	ll s = sqrt(x);
	while (s * s < x) {
		s++;
	}
	return s * s == x;
}

void solve() {
	ll l, r;
	cin >> l >> r;
	if (l <= 20 && r <= 40) {
		for (ll a = l; a <= r; a++) {
			for (ll b = l; b <= r; b++) {
				if (check(a * b + 1) && check(a + b)) {
					cout << a << " " << b << "\n";
					return;
				}
			}
		}
		cout << "-1\n";
		return;
	}
	l *= 2, r *= 2;
	ll a = sqrt(l), c, d;
	while (a * a < l) {
		a++;
	}
	if (a % 2 == 0) {
		if (a * a == l) {
			a += 2;
		}
		c = a * a / 2 - 1, d = a * a / 2 + 1;
	} else {
		a++;
		c = a * a / 2 - 1, d = a * a / 2 + 1;
	}
	if (c >= l / 2 && d <= r / 2) {
		cout << c << " " << d << "\n";
	} else {
		cout << "-1\n";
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