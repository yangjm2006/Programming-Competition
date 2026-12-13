#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long

const int N = 1e6 + 100;

ll a[N], tr1[N], tr2[N];

void pushup1(int u) { tr1[u] = (tr1[u << 1] | tr1[u << 1 | 1]); }
void pushup2(int u) { tr2[u] = (tr2[u << 1] & tr2[u << 1 | 1]); }

void build1(int u, int l, int r) {
	if (l == r) {
		tr1[u] = a[l];
		return;
	}
	int mid = l + r >> 1;
	build1(u << 1, l, mid);
	build1(u << 1 | 1, mid + 1, r);
	pushup1(u);
}
void build2(int u, int l, int r) {
	if (l == r) {
		tr2[u] = a[l];
		return;
	}
	int mid = l + r >> 1;
	build2(u << 1, l, mid);
	build2(u << 1 | 1, mid + 1, r);
	pushup2(u);
}

void update1(int u, int l, int r, int pos, int val) {
	if (l == r) {
		tr1[u] = val;
		return;
	}
	int mid = l + r >> 1;
	if (pos <= mid)
		update1(u << 1, l, mid, pos, val);
	else
		update1(u << 1 | 1, mid + 1, r, pos, val);
	pushup1(u);
}
void update2(int u, int l, int r, int pos, int val) {
	if (l == r) {
		tr2[u] = val;
		return;
	}
	int mid = l + r >> 1;
	if (pos <= mid)
		update2(u << 1, l, mid, pos, val);
	else
		update2(u << 1 | 1, mid + 1, r, pos, val);
	pushup2(u);
}

int query1(int u, int l, int r, int L, int R) {
	if (l >= L && r <= R) {
		return tr1[u];
	}
	int mid = l + r >> 1;
	ll ans = 0;
	if (L <= mid) ans |= query1(u << 1, l, mid, L, R);
	if (R > mid) ans |= query1(u << 1 | 1, mid + 1, r, L, R);
	return ans;
}
int query2(int u, int l, int r, int L, int R) {
	if (l >= L && r <= R) {
		return tr2[u];
	}
	int mid = l + r >> 1;
	ll ans = (1ll << 62) - 1;
	if (L <= mid) ans &= query2(u << 1, l, mid, L, R);
	if (R > mid) ans &= query2(u << 1 | 1, mid + 1, r, L, R);
	return ans;
}

void solve() {
	int n, m, q;
	cin >> n >> m >> q;
	map<int, int> mp;
	for (int i = 1; i <= n; i++) {
		cin >> a[i];
		mp[a[i]] = i;
	}
	build1(1, 1, n);
	build2(1, 1, n);
	while (q--) {
		int l, r;
		cin >> l >> r;
		int ans = 0;
		vector<pair<int, int>> vec;
		for (;;) {
			int val = query1(1, 1, n, l, r);
			if (mp.count(val) == 0) break;
			int pos = mp[val];
			if (pos >= l && pos <= r) {
				update1(1, 1, n, pos, 0);
				vec.push_back(make_pair(pos, val));
				mp[val] = -1;
				ans++;
			} else {
				break;
			}
		}
		for (auto& [pos, val] : vec) {
			update1(1, 1, n, pos, val);
			mp[val] = pos;
		}
		vec.clear();
		for (;;) {
			int val = query2(1, 1, n, l, r);
			if (mp.count(val) == 0) break;
			int pos = mp[val];
			if (pos >= l && pos <= r) {
				update2(1, 1, n, pos, (1ll << 62) - 1);
				vec.push_back(make_pair(pos, val));
				mp[val] = -1;
				ans++;
			} else {
				break;
			}
		}
		for (auto& [pos, val] : vec) {
			update2(1, 1, n, pos, val);
			mp[val] = pos;
		}
		if (ans == 2 * (r - l + 1))
			cout << r - l + 1 << '\n';
		else
			cout << ans << '\n';
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	solve();
	return 0;
}