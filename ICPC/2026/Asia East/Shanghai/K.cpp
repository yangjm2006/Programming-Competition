#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;
#define PII pair<int, int>
const int N = 1e6 + 100, inf = 4e18;

int n, p[N], c[N], t[N], Count = 0;
vector<ll> e[N], ans[N];
vector<PII> e2[N];
set<ll> s;

int dfn[N], low[N], stk[N], num = 0, top = 0, scc = 0;

ll lb(ll x) { return x & (-x); }
void update(ll x, ll d) {
	while (x <= n) {
		t[x] += d;
		x += lb(x);
	}
}
ll query(ll x) {
	ll ret = 0;
	while (x >= 1) {
		ret += t[x];
		x -= lb(x);
	}
	return ret;
}

void tarjan(ll u, ll last) {
	dfn[u] = low[u] = (++num);
	stk[++top] = u;
	for (auto [v, id] : e2[u]) {
		if (id == (last ^ 1)) {
			continue;
		}
		if (!dfn[v]) {
			tarjan(v, id), low[u] = min(low[u], low[v]);
		} else {
			low[u] = min(low[u], dfn[v]);
		}
	}
	if (dfn[u] == low[u]) {
		scc++;
		do {
			ll tmp = stk[top];
			ans[scc].push_back(tmp);
		} while (u != stk[top--]);
	}
}

void solve() {
	cin >> n;
	for (ll i = 1; i <= n; i++) {
		cin >> p[i];
	}
	for (ll i = 1; i <= n; i++) {
		cin >> c[i];
	}
	for (ll i = n; i >= 1; i--) {
		Count += query(p[i]);
		update(p[i], 1);
	}
	if (Count <= n) {
		for (ll i = 1; i <= n; i++) {
			auto pos = s.upper_bound(p[i]);
			while (pos != s.end()) {
				num++;
				e[p[i]].push_back(*pos);
				e[*pos].push_back(p[i]);
				e2[p[i]].push_back({*pos, 2 * num});
				e2[*pos].push_back({p[i], 2 * num + 1});
				pos++;
			}
			s.insert(p[i]);
		}
	} else {
		cout << -1;
		return;
	}
	num = 0;
	int sans = 0;
	map<PII, int> use;
	int vis[n + 5] = {};
	int vis2[n + 5] = {};

	for (int i = 1; i <= n; i++) {
		if (vis[i] == 1) continue;
		vector<int> dian;
		queue<int> q;
		q.push(i);
		vis[i] = 1;
		dian.push_back(i);
		while (!q.empty()) {
			int x = q.front();
			q.pop();
			for (int c : e[x]) {
				if (vis[c] == 1) continue;
				dian.push_back(c);
				q.push(c);
				vis[c] = 1;
			}
		}
		set<PII> bian;
		for (int c : dian) {
			for (int x : e[c]) {
				bian.insert({x, c});
				bian.insert({c, x});
			}
		}
		int mm = bian.size() / 2;
		int nn = dian.size();
		if (mm > nn) {
			cout << -1;
			return;
		}
		for (int x : dian) sans += c[x];
		if (mm == nn) {
			tarjan(dian[0], 0);
			int last = ans[scc][ans[scc].size() - 1];
			for (int x : ans[scc]) {
				vis2[x] = 1;
				use[{x, last}] = last;
				use[{last, x}] = last;
				last = x;
			}
			for (int x1 : ans[scc]) {
				queue<int> q;
				q.push(x1);
				while (!q.empty()) {
					int x = q.front();
					q.pop();
					for (int c : e[x]) {
						if (vis2[c] == 1) continue;
						vis2[c] = 1;
						q.push(c);
						use[{x, c}] = c;
						use[{c, x}] = c;
					}
				}
			}
		} else {
			int mmax = -1;
			int x1;

			for (int x : dian) {
				if (c[x] > mmax) {
					mmax = c[x];
					x1 = x;
				}
			}
			sans -= c[x1];
			queue<int> q;
			q.push(x1);
			vis2[x1] = 1;
			while (!q.empty()) {
				int x = q.front();
				q.pop();
				for (int c : e[x]) {
					if (vis2[c] == 1) continue;
					vis2[c] = 1;
					q.push(c);
					use[{x, c}] = c;
					use[{c, x}] = c;
				}
			}
		}
	}
	// for (int i = 1; i <= n; i++) {
	// 	for (auto c : e[i]) {
	// 		cout << i << " ? " << c << '\n';
	// 	}
	// }
	// for (auto [u, v] : use) {
	// 	cout << u.first << ' ' << u.second << "  =  " << v << '\n';
	// }

	int pos[n + 5];
	for (int i = 1; i <= n; i++) {
		pos[p[i]] = i;
	}

	cout << sans << '\n' << Count << '\n';
	for (int i = 1; i <= n; i++) {
		while (pos[i] != i) {
			int mypos = pos[i] - 1;
			int u = i, v = p[mypos];
			cout << mypos << ' ' << use[{u, v}] << '\n';
			p[mypos] = u;
			p[mypos + 1] = v;
			pos[u]--;
			pos[v]++;
		}
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	solve();
	return 0;
}