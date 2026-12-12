#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;

const int N = 2e6 + 100, inf = 4e18;

int n, w[N];

vector<int> e[N];

ll dp[N][3];

int root = 1;

void dfs(int u, int fa) {
	ll sum1 = 0, min2 = inf;
	ll sum0 = 0, min1 = inf;
	for (int v : e[u]) {
		if (v == fa) continue;
		dfs(v, u);
		dp[u][0] += dp[v][0];
		sum1 += dp[v][1];
		sum0 += dp[v][0];
	}
	for (int v : e[u]) {
		if (v == fa) continue;
		min1 = min(min1, sum0 - dp[v][0] + dp[v][1]);
		min2 = min(min2, sum0 - dp[v][0] + dp[v][2]);
	}
	// if (u == root && du[root] == 1) {
	// 	dp[u][1] = min(dp[u][0], sum1);
	// 	dp[u][0] += w[u];
	// } else {
	dp[u][1] = min(dp[u][0], sum1 + w[u]);
	dp[u][0] += w[u];
	dp[u][2] = min(min2 + w[u], min1);
	// }
}

void solve() {
	cin >> n;
	for (int i = 1; i <= n; i++) cin >> w[i];
	for (int i = 1; i <= n - 1; i++) {
		int u, v;
		cin >> u >> v;
		e[u].push_back(v);
		e[v].push_back(u);
	}
	dfs(root, 0);
	// for (int i = 1; i <= n; i++) {
	// 	cout << dp[i][0] << " " << dp[i][1] << '\n';
	// }
	cout << min(dp[root][2], dp[root][1]);
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	solve();
	return 0;
}