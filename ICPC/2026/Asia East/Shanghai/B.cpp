#include <bits/stdc++.h>
#define ll long long
using namespace std;

const int N = 2e6 + 100;

ll n, k;

string s1[N], s2[N];

string del0(string s) {
	string ans;
	bool f = 0;
	for (char c : s) {
		if (c == '1') f = 1;
		if (f) ans += c;
	}
	return ans;
}

ll num1[N], num2[N], num[N], tarlen;

void solve() {
	cin >> n >> k;
	k = n * n - k + 1;
	set<int> st1, st2;
	for (int i = 1; i <= n; i++) {
		cin >> s2[i];
		s1[i] = del0(s2[i]);
		num1[s1[i].size()]++;
		num2[s2[i].size()]++;
		st1.insert(s1[i].size());
		st2.insert(s2[i].size());
	}
	for (int len1 : st1) {
		for (int len2 : st2) {
			num[len1 + len2] += num1[len1] * num2[len2];
		}
	}
	for (int i = 1;; i++) {
		if (k > num[i]) {
			k -= num[i];
		} else {
			tarlen = k;
			break;
		}
	}
	cout << tarlen << "!!\n";
	for (int i = 0; i <= 10; i++) {
		cout << num[i] << "\n";
	}
	for (int len1 : st1) {
		for (int len2 : st2) {
			num1[len1] = 0;
			num2[len2] = 0;
			num[len1 + len2] = 0;
		}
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