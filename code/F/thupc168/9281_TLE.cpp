#include <bits/stdc++.h>

using namespace std;

struct Info {
    long long k;
    int p;
    int q;
};

struct MyMap {
    int grid[70][70] = {};

    int &operator[](pair<int, int> a) {
        return grid[a.first][a.second];
    }

    long long sum() const {
        long long cnt = 0;
        for(int i = 0;i < 70;i++) {
            for(int j = 0;j < 70;j++) {
                cnt += grid[i][j];
            }
        }

        return cnt;
    }
};

Info get(long long a) {
    int p = 0, q = 0;

    while(a % 2 == 0) {
        a /= 2;
        p++;
    }

    while(a % 3 == 0) {
        a /= 3;
        q++;
    }

    return Info({
        a,
        p,
        q
    });
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;

        vector<Info> a(n);
        bool same = true;
        int xm = numeric_limits<int>::min(), ym = numeric_limits<int>::min();
        long long sum = 0;
        MyMap a_cnt, left, down;

        for(int i = 0;i < n;i++) {
            long long in;
            cin >> in;

            if(same) {
                a[i] = get(in);
                if(i > 0) {
                    same = a[i].k == a[i - 1].k;
                }
                xm = max(a[i].p, xm);
                ym = max(a[i].q, ym);

                sum += in;
                a_cnt[{a[i].p, a[i].q}]++;
            }
        }

        if(!same) {
            cout << "No\n";
            continue;
        }

        Info sum_info = get(sum);
        if(xm > sum_info.p || ym > sum_info.q || a[a.size() - 1].k != sum_info.k) {
            cout << "No\n";
            continue;
        }

        auto dfs = [xm, ym, sum_info, &a_cnt, &left, &down](auto& self, int x, int y) -> bool {
            int c = a_cnt[{x, y}];
            if(x > 0) c += left[{x - 1, y}];
            if(y > 0) c += down[{x, y - 1}];

            if(x == sum_info.p && y == sum_info.q) {
                return (c == 1);
            }

            int next_x = (y == sum_info.q) ? x + 1 : x;
            int next_y = (y == sum_info.q) ? 0 : y + 1;

            if(x == sum_info.p) {
                if(c % 3 != 0) {
                    return false;
                }

                left[{x, y}] = 0;
                down[{x, y}] = c / 3;
                
                return self(self, next_x, next_y);
            }
            if(y == sum_info.q) {
                if(c % 2 != 0) {
                    return false;
                }

                left[{x, y}] = c / 2;
                down[{x, y}] = 0;
                
                return self(self, next_x, next_y);
            }

            if(c == 1) {
                return false;
            }

            for(int i = 0;i * 3 <= c;i++) {
                if((c - 3 * i) % 2 == 0) {
                    left[{x, y}] = (c - 3 * i) / 2;
                    down[{x, y}] = i;
                    
                    if(self(self, next_x, next_y)) {
                        return true;
                    }
                }
            }

            return false;
        };

        if(!dfs(dfs, 0, 0)) {
            cout << "No\n";
            continue;
        }

        cout << "Yes\n";

        int op_cnt = left.sum() + down.sum();

        cout << op_cnt << endl;

        vector<vector<vector<int>>> bucket(sum_info.p + 1, vector<vector<int>>(sum_info.q + 1));
        for(int i = 0;i < n;i++) {
            bucket[a[i].p][a[i].q].push_back(i + 1);
        }

        for(int i = 0;i <= sum_info.p; i++) {
            for(int j = 0;j <= sum_info.q;j++) {
                auto &b = bucket[i][j];

                for(int k = 0;k < left[{i, j}];k++) {
                    int u = b.back();
                    b.pop_back();

                    int v = b.back();
                    b.pop_back();

                    cout << "2 " << u << " " << v << endl;

                    bucket[i + 1][j].push_back(min(u, v));
                }
                for(int k = 0;k < down[{i, j}];k++) {
                    int u = b.back();
                    b.pop_back();

                    int v = b.back();
                    b.pop_back();

                    int w = b.back();
                    b.pop_back();

                    cout << "3 " << u << " " << v << " " << w << endl;

                    bucket[i][j + 1].push_back(min(u, min(v ,w)));
                }
            }
        }
    }

    return 0;
}