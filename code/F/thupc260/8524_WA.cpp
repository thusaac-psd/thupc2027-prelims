#include <bits/stdc++.h>

using u32 = unsigned;
using i64 = long long;
using u64 = unsigned long long;

const int N = 5e5 + 10;

const i64 INF = 1e18;

std::mt19937_64 rnd(time(0));

i64 myrand (i64 l, i64 r) {
    return rnd() % (r - l + 1) + l;
}

struct node {
    int s, x, y, z;
};

struct V {
    int id, x, y;
};

int n;
int x[N], y[N];

i64 a[N], s;

std::vector <V> S;
std::vector <node> ans;
std::vector <int> id[70][70];

void solve() {
    std::cin >> n;
    for (int i = 0; i < 70; ++i) {
        for (int j = 0; j < 70; ++j) {
            id[i][j].clear();
        }
    }
    s = 0;
    for (int i = 1; i <= n; ++i) {
        std::cin >> a[i];
        s += a[i];
    }
    S.clear();
    //2^x * 3^y
    for (int i = 1; i <= n; ++i) {
        if (s % a[i]) {
            std::cout << "No\n";
            return;
        }
        x[i] = y[i] = 0;

        i64 tmp = s / a[i];
        while (tmp % 2 == 0) tmp /= 2, ++x[i];
        while (tmp % 3 == 0) tmp /= 3, ++y[i];
        id[x[i]][y[i]].push_back(i);
        S.push_back((V){i, x[i], y[i]});
        if (tmp > 1) {
            std::cout << "No\n";
            return;
        }
    }

    ans.clear();
    while (S.size() > 1) {
        for (int i = 0; i < 70; ++i) {
            for (int j = 0; j < 70; ++j) {
                id[i][j].clear();
            }
        }

        int maxx = 0, maxy = 0;
        for (auto x : S) {
            id[x.x][x.y].push_back(x.id);
            maxx = std::max(maxx, x.x);
            maxy = std::max(maxy, x.y);
        }
        bool flag = 1;
        for (int i = 69; i >= 0; --i) {
            if (id[maxx][i].size() % 2) {
                flag = 0;
            }
        }
        if (!maxx && !maxy) {
            break;
        }
        S.clear();
        if (!flag || !maxx) {
            bool flag2 = 1;
            for (int i = 69; i >= 0; --i) {
                if (id[i][maxy].size() % 3) {
                    flag2 = 0;
                }
            }
            if (!flag2 || !maxy) {
                std::cout << "No\n";
                return;
            } else {
                for (int i = 0; i <= 69; ++i) {
                    for (int j = 0; j < id[i][maxy].size(); j += 3) {
                        ans.push_back((node){3, id[i][maxy][j], id[i][maxy][j + 1], id[i][maxy][j + 2]});
                        
                        int idx = std::min(id[i][maxy][j], std::min(id[i][maxy][j + 1], id[i][maxy][j + 2]));
                        S.push_back((V){idx, i, maxy - 1});
                    }
                    for (int j = 0; j < maxy; ++j) {
                        for (auto x : id[i][j]) {
                            S.push_back((V){x, i, j});
                        }
                    }
                }
            }
        } else {
            for (int i = 0; i <= 69; ++i) {
                for (int j = 0; j < id[maxx][i].size(); j += 2) {
                    ans.push_back((node){2, id[maxx][i][j], id[maxx][i][j + 1], 0});
                
                    int idx = std::min(id[maxx][i][j], id[maxx][i][j + 1]);
                    S.push_back((V){idx, maxx - 1, i});
                }
                for (int j = 0; j < maxx; ++j) {
                    for (auto x : id[j][i]) {
                        S.push_back((V){x, j, i});
                    }
                }
            }
        }
    }
    if (S[0].x || S[0].y) {
        std::cout << "No\n";
    } else {
        std::cout << "Yes\n" << ans.size() << "\n";
        for (auto x : ans) {
            std::cout << x.s << ' ' << x.x << ' ' << x.y;
            if (x.s == 3) {
                std::cout << ' ' << x.z << "\n";
            } else {
                std::cout << "\n";
            }
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::cout.tie(nullptr);

    int t;
    t = 1;
    std::cin >> t;
    
    while (t--) {
        solve();
    }

    return 0;
}