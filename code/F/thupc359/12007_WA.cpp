#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 2e5 + 5;
int n;
ll a[N];
bool flag = true;

struct Node1 {
    int id;
    __int128 val;
    bool operator < (const Node1 &x) const {
        if (val != x.val) return val > x.val;
        else return id > x.id;
    }
};
priority_queue<Node1> qu;

struct Node2 {
    int d;
    int op[3];
};
vector<Node2> ans;

ll get_base(ll x) {
    while (x % 2 == 0) x /= 2;
    while (x % 3 == 0) x /= 3;
    return x;
}

void init() {
    while (!qu.empty()) qu.pop();
    ans.clear();
    flag = true;
}

void solve() {
    init();
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
    }

    ll base = get_base(a[1]);
    for (int i = 2; i <= n; i++) {
        if (get_base(a[i]) != base) {
            cout << "No\n";
            return;
        }
    }

    for (int i = 1; i <= n; i++) {
        qu.push({i, (__int128)a[i]});
    }

    while (qu.size() > 1) {
        vector<int> id;
        __int128 val = qu.top().val;
        int cnt = 0, p = -1;

        while (!qu.empty() && val == qu.top().val) {
            id.push_back(qu.top().id);
            cnt++;
            qu.pop();
        }

        if (cnt == 1) {
            flag = false;
            break;
        }

        int op2 = cnt / 2 - cnt % 2;
        for (int i = 1; i <= op2; i++) {
            ++p;
            qu.push({id[p], val * 2});
            int u = id[p];
            ++p;
            int v = id[p];
            ans.push_back({2, u, v, 0});
        }

        int op3 = (cnt - 2 * op2) / 3;
        for (int i = 1; i <= op3; i++) {
            ++p;
            qu.push({id[p], val * 3});
            int u = id[p];
            ++p;
            int v = id[p];
            ++p;
            int w = id[p];
            ans.push_back({3, u, v, w});
        }
    }

    if (!flag) {
        cout << "No\n";
        return ;
    }
    cout << "Yes\n";
    cout << ans.size() << "\n";
    for (auto c : ans) {
        cout << c.d << " ";
        for (int i = 0; i < c.d; i++) {
            cout << c.op[i] << " ";
        }
        cout << "\n";
    }
}

int main() {
	
    int t;
    cin >> t;
    while (t--) {
        solve();
    }
    return 0;
}