#include <bits/stdc++.h>
#define int long long
#define ll long long
using namespace std;

ll n, in;
void calc(ll st) {
	if (n - st + 1 == 2) {
		cout << "? " << st << " " << st + 1 << endl;
		cin >> in;
		if (in == 2) {
			cout << "? " << st << " " << st + 1 << endl;
			cin >> in;
			cout << "over" << endl;
		} else {
			cout << "over" << endl;
		}
		return;
	}
	if (st >= n) {
		cout << "over" << endl;
		return;
	}
	ll jud1, jud2, jud3, pos;
	queue<ll> q;
	cout << "? " << st << " " << st + 1 << endl;
	cin >> jud1;
	cout << "? " << st << " " << st + 2 << endl;
	cin >> jud2;
	pos = st + 3;
	if (jud1 == 2 && jud2 == 0) {
		q.push(st + 1);
		q.push(st + 2);
	} else if (jud1 == 2 && jud2 == -2) {
		q.push(st + 1);
	} else if (jud1 == -2 && jud2 == 0) {
		q.push(st);
	} else if (jud1 == -2 && jud2 == 2) {
		q.push(st);
		q.push(st + 2);
	} else if (jud1 == 0 && jud2 == 2) {
		q.push(st);
		q.push(st + 1);
		q.push(st + 2);
	} else if (jud1 == 0 && jud2 == -2) {
	} else {
		cout << "? " << st << " " << st + 1 << endl;
		cin >> jud3;
		if (jud3 == -2) {
		} else {
			q.push(st);
			q.push(st + 1);
			q.push(st + 2);
		}
	}
	while (!q.empty() && pos <= n) {
		ll now = q.front();
		q.pop();
		cout << "? " << now << " " << pos << endl;
		cin >> in;
		if (in == 0) {
			q.push(pos);
		}
		pos++;
	}
	while (!q.empty()) {
		ll now1 = q.front();
		q.pop();
		ll now2 = q.front();
		q.pop();
		cout << "? " << now1 << " " << now2 << endl;
		cin >> in;
	}
	calc(pos);
}

void solve() {
	cin >> n;
	calc(1);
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