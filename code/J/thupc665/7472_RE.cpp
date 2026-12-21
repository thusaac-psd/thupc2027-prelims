#include <bits/stdc++.h>
using namespace std;
struct Sim {
	int n;
	string s, cur;
	set<int> st[2];
	vector<int> ops, flips;
	void init(const string &t) {
		n = t.size(), s = t, cur = string(n, '0');
		st[0].clear(), st[1].clear(), ops.clear();
		for(int i = 0; i < n; ++i) st[0].insert(i);
	}
	void flip(int p) {
		int b = cur[p] - '0';
		st[b].erase(p), cur[p] = '0' + (b ^ 1), st[b ^ 1].insert(p), flips.push_back(p);
	}
	void op(int i) {
		flips.clear();
		int c = cur[i] - '0';
		auto it = st[c].lower_bound(i);
		int pv = (it == st[c].begin() ? -1 : *prev(it));
		auto it2 = st[c].upper_bound(i);
		int nx = (it2 == st[c].end() ? -1 : *it2);
		if(pv != -1) flip(pv);
		if(nx != -1) flip(nx);
		flip(i), ops.push_back(i);
	}
	bool ok() { return cur == s && (int)ops.size() <= n - 1; }
};
inline bool run(Sim sim, const vector<int> &plan, string s, vector<int> &ans) {
    sim.init(s);
    for(int i : plan) sim.op(i);
    if(sim.ok()) {
        ans = sim.ops;
        return 1;
    }
    return 0;
}
inline void sol() {
    int n;
    string s;
    cin >> n >> s;
    if(!((s[0] == s[1]) || (s[n - 2] == s[n - 1])) && !(s.find("000") != string::npos || s.find("111") != string::npos)) {
        cout << -1 << "\n";
        return;
    }
    Sim sim;
    vector<int> ans;
    bool f = 0;
    vector<int> p;
    for(int i = 0; i < n; ++i) if(s[i] == '1' && i + 2 < n) p.push_back(i + 1), p.push_back(i + 2);
    if(run(sim, p, s, ans)) f = 1;
    if(!f) {
        vector<int> p;
        for(int i = n - 1; i >= 0; --i) if(s[i] == '1' && i - 2 >= 0) p.push_back(i - 1), p.push_back(i - 2);
        if(run(sim, p, s, ans)) f = 1;
    }
    if(!f) {
        vector<int> p;
        int l = 0, r = n - 1;
        if(s[0] == '1' && s[1] == '1') p.push_back(0), l = 2;
        if(s[n - 1] == '1' && s[n - 2] == '1') p.push_back(n - 1), r = n - 3;
        for(int i = l; i <= r; ++i) if(s[i] == '1' && i + 2 <= r + 1) p.push_back(i + 1), p.push_back(i + 2);
        if(run(sim, p, s, ans)) f = 1;
    }
    if(!f) {
        cout << -1 << "\n";
        return;
    }
    cout << ans.size() << "\n";
    for(int i = 0; i < (int)ans.size(); ++i) cout << ans[i] + 1 << " ";
    cout << "\n";
}
signed main() {
	cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
	int T; cin >> T;
	while(T--) sol();
	return 0;
}