#include <bits/stdc++.h>
using namespace std;
struct sim {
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
		st[b].erase(p), cur[p] = '0' + (b ^ 1), st[b ^ 1].insert(p);
		flips.push_back(p);
	}
	void op(int i){
        flips.clear();
        int c = cur[i]-'0';
        auto it = st[c].lower_bound(i);         
        int pv = (it == st[c].begin() ? -1 : *prev(it));
        auto it2 = st[c].upper_bound(i);         
        int nx = (it2 == st[c].end() ? -1 : *it2);
        if(~pv) flip(pv);
        if(~nx) flip(nx);
        flip(i);
        ops.push_back(i);
    }
	bool ok() { return cur == s && ops.size() <= n - 1; }
};
inline void sol() {
    int n;
    string s;
    cin >> n >> s;
    sim sim;
    vector<int> ans;
    bool f = 0;
    sim.init(s);
    for(int i = 1; i < n; ++i) if(sim.cur[i - 1] != s[i - 1]) sim.op(i);
    if(sim.ok()) ans = sim.ops, f = 1;
    if(!f) {
        sim.init(s);
        for(int i = n - 2; i >= 0; --i) if(sim.cur[i + 1] != s[i + 1]) sim.op(i);
        if(sim.ok()) ans = sim.ops, f = 1;
    }
    if(!f) {
        vector<int> bonds;
        for(int j = 1; j < n - 2; ++j) if(s[j] == s[j + 1]) bonds.push_back(j);
        for(int j : bonds) {
            if(f) break;
            sim.init(s);
            for(int i = 1; i <= j; ++i) if(sim.cur[i - 1] != s[i - 1]) sim.op(i);
            for(int i = n - 2; i >= j + 2; --i) if(sim.cur[i + 1] != s[i + 1]) sim.op(i);
            vector<int> pre = sim.ops;
            vector<vector<int>> seqs = {{}};
            for(int a : {j, j + 1, j + 2}) {
                seqs.push_back({a});
                for(int b : {j, j + 1, j + 2}) seqs.push_back({a, b});
            }
            for(auto &sq : seqs) {
                sim.init(s);
                for(int i : pre) sim.op(i);
                bool bad = 0;
                for(int i : sq) {
                    sim.op(i);
                    for(int p : sim.flips) if(p < j || p > j + 2) bad = 1;
                }
                if(!bad && sim.ok()) {
                    ans = sim.ops, f = 1;
                    break;
                }
            }
        }
    }
    if(!f) cout << -1 << "\n";
    else {
        cout << ans.size() << "\n";
        for(int i : ans) cout << i + 1 << " ";
        cout << "\n";
    }
}
signed main() {
	cin.tie(0), cout.tie(0), ios::sync_with_stdio(0);
	int T; cin >> T;
	while(T--) sol();
	return 0;
}