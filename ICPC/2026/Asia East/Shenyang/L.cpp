#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int N = 2e6 + 100;

void solve() {
	string s, ans;
	cin >> s;
	for (auto i : s) {
		if (i != '-') {
			ans.push_back(i);
			if (ans.size() >= 2 && ans[ans.size() - 1] == ans[ans.size() - 2]) {
				ans.pop_back();
			} else if (ans.size() >= 3 && ans[ans.size() - 1] == ans[ans.size() - 3]) {
				ans.pop_back();
			}
		} else if (!ans.empty()) {
			ans.pop_back();
		}
	}
	if (ans.empty()) {
		cout << "-\n";
	} else {
		cout << ans << "\n";
	}
}

signed main() {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int T;
	cin >> T;
	while (T--) solve();
	return 0;
}