#include <bits/stdc++.h>
using namespace std;
using i64 = long long;
using u64 = unsigned long long;
using ld = long double;
using i128 = __int128;
const i64 inf = 1e18;
const i64 P = 998244353;
using vi = vector<int>;
struct Hash {
    size_t operator()(const auto &a) const {
        uint64_t h = 1;
        for (auto x : a) {
            h = h * 0x9e3779b185ebca87ULL + x;
        }
        return h ^ (h >> 32);
    }
};
void solve() {
    int n;
    cin >> n;
    vector<i64> a(n);
    i64 sum = 0, g = 0;
    for(int i = 0; i < n; i++) {
        cin >> a[i];
        sum += a[i];
        g = gcd(a[i], g);
    }
    for(int i = 0; i < n; i++) {
        if(sum % a[i] != 0) {
            cout <<"No" << '\n';
            return;
        }
    }
    sum /= g;
    for(int i = 0; i < n; i++)
        a[i] /= g;
    auto check = [&](i64 x) {
        while(x % 3 == 0) {
            x /= 3;
        }
        while(x % 2 == 0) {
            x /= 2;
        }
        return int(x == 1);
    };
    auto getp = [&](i64 x) {
        int u = 0, v = 0;
        while(x % 3 == 0) {
            x /= 3;
            u += 1;
        }
        while(x % 2 == 0) {
            x /= 2;
            v += 1;
        }
        return array<int, 2>{u, v};
    };
    unordered_map<array<int, 2>, vi, Hash> f;
    for(int i = 0; i < n; i++) {
        if(check(a[i]) == 0) {
            cout << "No" << '\n';
            return;
        }
    }
    if(check(sum) == 0) {
        cout << "No" << '\n';
        return;
    }
    auto [N, M] = getp(sum);
    for(int i = 0; i < n; i++) {
        auto [u, v] = getp(a[i]);
        f[{u, v}].push_back(i + 1);
    }
    vector<vi> ans;
    for(int i = 0; i < N; i++) {
        vector<i64> need(M, 0);
        for(int j = M; j >= 0; j--) {
            if(j != M && need[j]) {
                while(need[j] && f[{i, j}].size() >= 2) {
                    auto u = f[{i, j}].back();
                    f[{i, j}].pop_back();
                    auto v = f[{i, j}].back();
                    f[{i, j}].pop_back();
                    if(u > v)
                        swap(u, v);
                    f[{i, j + 1}].push_back(u);
                    ans.push_back({u, v});
                    need[j]--;
                }
                if(need[j]) {
                    if(j == 0) {
                        cout << "No" << '\n';
                        return;
                    }
                    need[j - 1] += 2 * need[j] - int(f[{i, j}].size());
                }
            }
            if(f[{i, j}].size() % 3 != 0) {
                if(j == 0) {
                    cout << "No" << '\n';
                    return;
                }
                if(need[j - 1] == 0)
                    need[j - 1] = (3 - int(f[{i, j}].size()) % 3) % 3;
            }
        }
        for(int j = 1; j <= M - 1; j++) {
            while(need[j] && f[{i, j}].size() >= 2) {
                auto u = f[{i, j}].back();
                f[{i, j}].pop_back();
                auto v = f[{i, j}].back();
                f[{i, j}].pop_back();
                if(u > v)
                    swap(u, v);
                f[{i, j + 1}].push_back(u);
                ans.push_back({u, v});
                need[j]--;
            }
        }
        for(int j = 0; j <= M; j++) {
            while(f[{i, j}].size()) {
                auto u = f[{i, j}].back();
                f[{i, j}].pop_back();
                auto v = f[{i, j}].back();
                f[{i, j}].pop_back();
                auto w = f[{i, j}].back();
                f[{i, j}].pop_back();
                if(u > v)
                    swap(u, v);
                if(v > w)
                    swap(v, w);
                if(u > v)
                    swap(u, v);
                f[{i + 1, j}].push_back(u);
                ans.push_back({u, v, w});
            }
        }
    }
    for(int j = 0; j < M; j++) {
        int i = N;
        if(int(f[{i, j}].size()) % 2 != 0) {
            cout << "No" << '\n';
            return;
        }
        while(f[{i, j}].size()) {
            auto u = f[{i, j}].back();
            f[{i, j}].pop_back();
            auto v = f[{i, j}].back();
            f[{i, j}].pop_back();
            if(u > v)
                swap(u, v);
            f[{i, j + 1}].push_back(u);
            ans.push_back({u, v});
        }
    }
    cout << "Yes" << '\n';
    cout << int(ans.size()) << '\n';
    for(auto v : ans) {
        cout << v.size() << ' ';
        for(auto x : v)
            cout << x << ' ';
        cout << '\n';
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout << fixed << setprecision(10);
    int t = 1;
    cin >> t;
    while(t--) {
        solve();
    }
    return 0;
}