#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll inf = 1e17;

void solve() {
	ll n, m, A, B, C;
	cin >> n >> m >> A >> B >> C;
	ll f[m + 10][m + 10], mn[m + 10], tmp[m + 10][m + 10], add[m + 10];
	for (ll i = 0; i <= m; i++) {
		mn[i] = inf;
		add[i] = 0;
		for (ll j = 0; j <= m; j++) {
			f[i][j] = inf;
		}
	}
	mn[0] = f[0][0] = 0;
	for (ll i = 1, cur; i <= n; i++) {
		cin >> cur;
		for (ll j = 0; j <= m; j++) {
			tmp[cur][j] = f[cur][j] + add[cur];
			tmp[j][cur] = f[j][cur] + add[j];
		}
		for (ll j = 0; j <= m; j++) {
			f[cur][j] = min({mn[j] + C, tmp[cur][j] + B, tmp[j][cur] + B, tmp[cur][j] + A});
		}
		add[cur] = 0;
		for (ll j = 0; j <= m; j++) {
			if (j != cur) {
				mn[j] += A;
				add[j] += A;
			}
		}
		/*for (ll j = 0; j <= m; j++) {
			if (j != cur) {
				mn[j] += A;
			}
			for (ll k = 0; k <= m; k++) {
				if (j != cur) {
					f[j][k] += A;
				}
			}
		}*/
		mn[cur] = f[cur][0];
		for (ll j = 1; j <= m; j++) {
			mn[cur] = min(mn[cur], f[cur][j]);
		}
	}
	ll ans = inf;
	for (ll i = 0; i <= m; i++) {
		ans = min(ans, mn[i]);
	}
	cout << ans << "\n";
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}