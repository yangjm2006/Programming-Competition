#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long

const int N = 1e6 + 100;

int n, d, a[N];
bool vis[N];

const int INF = -1e20;

void solve() {
	cin >> n >> d;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
	}
	for (int i = 1; i <= n; i++) vis[i] = 0;
	int ans = 0;
	for (;;) {
		bool flg = 1;
		for (int i = 1; i <= n; i++) {
			flg &= vis[i];
		}
		if (flg) break;
		ans++;
		int bg = -INF, ed = -INF;
		for (int i = 1; i <= n; i++) {
			if (vis[i]) continue;
			if (a[i] <= bg + d - 1) {
				vis[i] = 1;
				ed = a[i];
			} else {
				if (a[i] >= ed + 2 * d) {
					bg = a[i];
					ed = a[i];
					vis[i] = 1;
				}
			}
		}
		for (int i = 1; i <= n; i++) cout << vis[i] << " ";
		cout << '\n';
	}
	cout << ans << '\n';
}

signed main() {
	// ios::sync_with_stdio(false);
	// cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}