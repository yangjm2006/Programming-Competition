#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long

const int N = 1e6 + 100;
const int B = 5e2;

struct Query {
	int l, r, id;
	bool operator<(const Query& other) const {
		if (l / B == other.l / B) return r < other.r;
		return l < other.l;
	}
} q[N];

int a[N], L[N], R[N], ans[N], vis[N];

vector<int> vec[N];

int cnt = 0, curL = 1, curR = 0;

int n, m, k;

bool isIn(int pos) { return pos >= curL && pos <= curR; }

void add(int pos) {
	if (isIn(L[pos])) {
		if (vis[pos]++ == 0) cnt++;
	}
	if (isIn(R[pos])) {
		if (vis[pos]++ == 0) cnt++;
	}
	for (auto it = lower_bound(vec[pos].begin(), vec[pos].end(), curL); it != vec[pos].end(); it++) {
		int x = *it;
		if (x > curR) break;
		if (vis[x]++ == 0) cnt++;
	}
}

void del(int pos) {
	if (isIn(L[pos])) {
		if (--vis[pos] == 0) cnt--;
	}
	if (isIn(R[pos])) {
		if (--vis[pos] == 0) cnt--;
	}
	for (auto it = lower_bound(vec[pos].begin(), vec[pos].end(), curL); it != vec[pos].end(); it++) {
		int x = *it;
		if (x > curR) break;
		if (--vis[x] == 0) cnt--;
	}
}

void Mo() {
	sort(q + 1, q + 1 + k);
	for (int i = 1; i <= k; i++) {
		while (curR < q[i].r) add(++curR);
		while (curL > q[i].l) add(--curL);
		while (curR > q[i].r) del(curR--);
		while (curL < q[i].l) del(curL++);
		ans[q[i].id] = q[i].r - q[i].l + 1 - cnt;
		// cout << q[i].id << "::\n";
		// for (int o = 1; o <= n; o++) cout << vis[o] << " ";
		// cout << '\n';
	}
}

void solve() {
	cin >> n >> m >> k;
	for (int i = 1; i <= n; i++) cin >> a[i];
	for (int i = 1; i <= k; i++) {
		cin >> q[i].l >> q[i].r;
		q[i].id = i;
	}
	for (int i = 1; i <= n; i++) {
		L[i] = R[i] = -1;
		for (int j = i + 1; j <= n; j++) {
			if ((a[i] | a[j]) != a[i] && (a[i] | a[j]) != a[j]) {
				R[i] = j;
				vec[j].push_back(i);
				break;
			}
		}
		for (int j = i - 1; j >= 1; j--) {
			if ((a[i] | a[j]) != a[i] && (a[i] | a[j]) != a[j]) {
				L[i] = j;
				vec[j].push_back(i);
				break;
			}
		}
	}
	// for (int i = 1; i <= n; i++) {
	// 	cout << i << ": " << L[i] << " " << R[i] << "     ";
	// 	for (int x : vec[i]) cout << x << " ";
	// 	cout << '\n';
	// }
	Mo();
	for (int i = 1; i <= k; i++) cout << ans[i] << '\n';
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	solve();
	return 0;
}