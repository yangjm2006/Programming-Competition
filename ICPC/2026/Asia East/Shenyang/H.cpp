#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 1e17;

void solve() {
	ll n;
	cin >> n;
	string s[n + 10];
	ll P[n + 10], V[n + 10];
	for (ll i = 1; i <= n; i++) {
		cin >> s[i];
		s[i] = " " + s[i];
	}
	for (ll j = 1, pos, val; j <= n; j++) {
		for (ll i = 1; i <= n; i++) {
			if (s[i][j] != '.') {
				pos = P[j] = i;
				val = V[j] = s[i][j];
				break;
			}
		}
		ll L = 1, R = n;
		for (ll l = pos; l >= L; l--) {
			if (s[l][j - 1] != '.') {
				L = l + 1;
				break;
			}
		}
		for (ll l = pos; l <= R; l++) {
			if (s[l][j - 1] != '.') {
				R = l - 1;
				break;
			}
		}
		for (ll l = L; l <= R; l++) {
			s[l][j - 1] = val;
		}
		if (L == 1) {
			for (ll k = j - 2; k >= 1; k--) {
				for (ll l = L; l <= R; l++) {
					if (s[l][k] != '.') {
						R = l - 1;
						break;
					}
				}
				for (ll l = L; l <= R; l++) {
					s[l][k] = val;
				}
			}
		} else {
			for (ll k = j - 2; k >= 1; k--) {
				for (ll l = R; l >= L; l--) {
					if (s[l][k] != '.') {
						L = l + 1;
						break;
					}
				}
				for (ll l = L; l <= R; l++) {
					s[l][k] = val;
				}
			}
		}
	}
	for (ll j = 1; j <= n; j++) {
		for (ll i = 1; i <= n; i++) {
			if (s[i][j] == '.') {
				s[i][j] = V[j];
			}
		}
	}
	for (ll i = 1; i <= n; i++) {
		for (ll j = 1; j <= n; j++) {
			cout << s[i][j];
		}
		cout << "\n";
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T = 1;
	while (T--) solve();
	return 0;
}