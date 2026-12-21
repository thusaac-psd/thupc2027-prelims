/*
发现一定是合并到 a[1]

感觉能合并就合并很对啊。

*/
#include <bits/stdc++.h>
#define int long long

using namespace std;

bool check(int c) {
    if (c == 1) return 0;
    while (c % 2 == 0) c /= 2;
    while (c % 3 == 0) c /= 3;
    return c == 1;
}

struct node {
    int op, x, y, z;    
};

map<int, int> cnt;
map<int, set<int>> pos;

signed main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T; cin >> T;
    
    while (T--) {
        int n; cin >> n;
        cnt.clear();
        pos.clear();
        
        for (int i = 1; i <= n; ++i) {
            int x; cin >> x;
            ++cnt[x];
            pos[x].insert(i);
        }
        bool flag = 1;
        vector<node> ans;
        while (cnt.size() > 1 && flag) {
            auto it = cnt.begin();
            if (!check(it->second)) {
                flag = 0; break;
            }
            int c2 = 0, c3 = 0, x = it->second;
            while (x % 2 == 0) x /= 2, ++c2;
            while (x % 3 == 0) x /= 3, ++c3;
            
            
            vector<int> tmp, ntmp;
            for (auto v : pos[it->first]) tmp.emplace_back(v);
            
            while (c2--) {
                while (tmp.size()) {
                    int x = tmp.back();
                    tmp.pop_back();
                    int y = tmp.back();
                    tmp.pop_back();
                    ans.push_back({2, y, x, -1});
                    ntmp.emplace_back(y);
                }
                tmp.swap(ntmp); ntmp.clear();
            }
            
            while (c3--) {
                while (tmp.size()) {
                    int x = tmp.back();
                    tmp.pop_back();
                    int y = tmp.back();
                    tmp.pop_back();
                    int z = tmp.back();
                    tmp.pop_back();
                    ans.push_back({3, z, y, x});
                    ntmp.emplace_back(z);
                }
                tmp.swap(ntmp); ntmp.clear();
            }
            
            int p = *tmp.begin();
            int sum = it->first * it->second;
            
            ++cnt[sum];
            pos[sum].insert(p);
            pos[it->first].clear();
            cnt.erase(cnt.begin());
            
        }
        if (!check(cnt.begin()->second)) {
            flag = 0;
        }
        cout << (flag ? "Yes\n" : "No\n");
        if (flag) {
            auto it = cnt.begin();
            if (!check(it->second)) {
                flag = 0; break;
            }
            int c2 = 0, c3 = 0, x = it->second;
            while (x % 2 == 0) x /= 2, ++c2;
            while (x % 3 == 0) x /= 3, ++c3;
            
            
            vector<int> tmp, ntmp;
            for (auto v : pos[it->first]) tmp.emplace_back(v);
            
            while (c2--) {
                while (tmp.size()) {
                    int x = tmp.back();
                    tmp.pop_back();
                    int y = tmp.back();
                    tmp.pop_back();
                    ans.push_back({2, y, x, -1});
                    ntmp.emplace_back(y);
                }
                tmp.swap(ntmp); ntmp.clear();
            }
            
            while (c3--) {
                while (tmp.size()) {
                    int x = tmp.back();
                    tmp.pop_back();
                    int y = tmp.back();
                    tmp.pop_back();
                    int z = tmp.back();
                    tmp.pop_back();
                    ans.push_back({3, z, y, x});
                    ntmp.emplace_back(z);
                }
                tmp.swap(ntmp); ntmp.clear();
            }
            cout << ans.size() << '\n';
            for (auto [op, x, y, z] : ans) {
                if (op == 2) cout << 2 << ' ' << x << ' ' << y << '\n';
                else cout << 3 << ' ' << x << ' ' << y << ' ' << z << '\n';
            }
        }
    }
    
    return 0;
}
/*
线段树开 4 倍空间了吗？
递归函数递归了吗？
离散化 pb 了吗？
代码交对了吗，交到对应地方了吗
看清楚到底是不是多测
注意你的线段树和树状数组的范围
*/