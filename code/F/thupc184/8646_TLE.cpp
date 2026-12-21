#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

const int MAXN = 200005;
int n;
ll a[MAXN];
map<ll, int> cnt; 
map<ll, pair<int, int>> plan;

int op_cnt = 0;
int ops_type[MAXN];
int ops[MAXN][3];

bool check_prime(ll x) {
    while (x % 2 == 0) x /= 2;
    while (x % 3 == 0) x /= 3;
    return x == 1;
}

bool dfs() {
    if (cnt.size() == 1 && cnt.begin()->second == 1) return true;
    auto it = cnt.begin();
    ll v = it->first;
    int c = it->second;
    if (c == 1) return false;
    int start_i = c % 2;
    for (int i = start_i; i <= c / 3; i += 2) {
        int rem = c - 3 * i;
        int j = rem / 2;
        cnt.erase(v); 
        if (i > 0) cnt[3 * v] += i;
        if (j > 0) cnt[2 * v] += j;
        plan[v] = {i, j};
        if (dfs()) return true;
        if (i > 0) {
            cnt[3 * v] -= i;
            if (cnt[3 * v] == 0) cnt.erase(3 * v);
        }
        if (j > 0) {
            cnt[2 * v] -= j;
            if (cnt[2 * v] == 0) cnt.erase(2 * v);
        }
        cnt[v] = c;
        plan.erase(v);
    }
    return false;
}

void solve() {
    cin >> n;
    cnt.clear();
    plan.clear();
    op_cnt = 0;
    ll sum = 0;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        cnt[a[i]]++;
        sum += a[i];
    }
    if (!check_prime(sum)) {
        cout << "No\n";
        return;
    }
    if (!dfs()) {
        cout << "No\n";
        return;
    }
    
    cout << "Yes\n";
    
    map<ll, vector<int>> pos;
    for (int i = 1; i <= n; i++) {
        pos[a[i]].push_back(i);
    }
    
    for (auto it = plan.begin(); it != plan.end(); ++it) {
        ll v = it->first;
        int i = it->second.first;  
        int j = it->second.second; 
        if(pos[v].size() < (3 * i + 2 * j)){
        	cout << "No\n";
        	return ;
		}
        for (int k = 0; k < i; k++) {
            int id1 = pos[v].back(); pos[v].pop_back();
            int id2 = pos[v].back(); pos[v].pop_back();
            int id3 = pos[v].back(); pos[v].pop_back();
            int mn = min({id1, id2, id3});
            op_cnt++;
            ops_type[op_cnt] = 3;
            ops[op_cnt][0] = id1; ops[op_cnt][1] = id2; ops[op_cnt][2] = id3;
            pos[3 * v].push_back(mn);
        }
        
        for (int k = 0; k < j; k++) {
            int id1 = pos[v].back(); pos[v].pop_back();
            int id2 = pos[v].back(); pos[v].pop_back();
            int mn = min(id1, id2);
            op_cnt++;
            ops_type[op_cnt] = 2;
            ops[op_cnt][0] = id1; ops[op_cnt][1] = id2;
            pos[2 * v].push_back(mn);
        }
    }
    
    cout << op_cnt << '\n';
    for (int k = 1; k <= op_cnt; k++) {
        if (ops_type[k] == 3) {
            cout << "3 " << ops[k][0] << ' ' << ops[k][1] << ' ' << ops[k][2] << '\n';
        } else {
            cout << "2 " << ops[k][0] << ' ' << ops[k][1] << '\n';
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T --) solve();
    return 0;
}
