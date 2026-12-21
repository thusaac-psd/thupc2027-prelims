#include <bits/stdc++.h>

using namespace std;

struct Info {
    long long k;
    long long p;
    long long q;
};

struct MyMap {
    long long grid[70][70] = {};

    long long &operator[](pair<long long, long long> a) {
        return grid[a.first][a.second];
    }

    long long sum() const {
        long long cnt = 0;
        for(long long i = 0;i < 70;i++) {
            for(long long j = 0;j < 70;j++) {
                cnt += grid[i][j];
            }
        }

        return cnt;
    }
};

Info get(long long a) {
    long long p = 0, q = 0;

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

    long long t;
    cin >> t;
    while(t--) {
        long long n;
        cin >> n;

        vector<Info> a(n);
        bool same = true;
        long long xm = numeric_limits<long long>::min(), ym = numeric_limits<long long>::min();
        long long sum = 0;
        MyMap a_cnt, left, down;

        for(long long i = 0;i < n;i++) {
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

        /*

        auto dfs = [xm, ym, sum_info, &a_cnt, &left, &down](auto& self, long long x, long long y) -> bool {
            long long c = a_cnt[{x, y}];
            if(x > 0) c += left[{x - 1, y}];
            if(y > 0) c += down[{x, y - 1}];

            if(x == sum_info.p && y == sum_info.q) {
                return (c == 1);
            }

            long long next_x = (y == sum_info.q) ? x + 1 : x;
            long long next_y = (y == sum_info.q) ? 0 : y + 1;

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

                left[{x, y}] = c >> 1;
                down[{x, y}] = 0;
                
                return self(self, next_x, next_y);
            }

            if(c == 1) {
                return false;
            }

            for(long long i = (c & 1);i * 3 <= c;i += 2) {
                left[{x, y}] = (c - 3 * i) >> 1;
                down[{x, y}] = i;
                
                if(self(self, next_x, next_y)) {
                    return true;
                }
            }

            return false;
        };

        if(!dfs(dfs, 0, 0)) {
            cout << "No\n";
            continue;
        }

        */

        bool flag = true;

        for(long long i = 0;i < sum_info.p && flag;i++) {
            vector<long long> c(sum_info.q + 1, 0), y(sum_info.q + 1, 0);
            vector<long long> par(sum_info.q + 1, 0);

            for(long long j = 0;j <= sum_info.q;j++) {
                c[j] = a_cnt[{i, j}] + ((i > 0) ? left[{i - 1, j}] : 0);
            }

            for(long long j = 0;j < sum_info.q;j++) {
                par[j] = (c[j] + ((j > 0) ? par[j - 1] : 0)) & 1;
            }

            if((c[sum_info.q] + ((sum_info.q > 0) ? par[sum_info.q - 1] : 0)) & 1) {
                flag = false;
                break;
            }

            y[sum_info.q] = 0;
            for(long long j = sum_info.q - 1;j >= 0;j--) {
                long long need = max(0ll, 3 * y[j + 1] - c[j + 1]);

                if((need & 1) != par[j]) {
                    need++;
                }

                y[j] = need;
            }

            for(long long j = 0;j <= sum_info.q;j++) {
                long long re = c[j] + ((j > 0) ? y[j - 1] : 0) - 3 * y[j];

                if(re < 0 || re & 1) {
                    flag = false;
                    break;
                }

                left[{i, j}] = re >> 1;
                down[{i, j}] = y[j];
            }
        }

        if(flag) {
            long long ca = 0;
            for(long long i = 0;i < sum_info.q;i++) {
                long long c = a_cnt[{sum_info.p, i}] + ca + ((sum_info.p > 0) ? left[{sum_info.p - 1, i}] : 0);

                if(c % 3 != 0) {
                    flag = false;
                    break;
                }

                left[{sum_info.p, i}] = 0;
                down[{sum_info.p, i}] = c / 3;
                
                ca = c / 3;
            }

            if(flag) {
                long long c_end = a_cnt[{sum_info.p, sum_info.q}] + ca + ((sum_info.p > 0) ? left[{sum_info.p - 1, sum_info.q}] : 0);
                if(c_end != 1) {
                    flag = false;
                }
            }
        }

        if(!flag) {
            cout << "No\n";
            continue;
        }

        cout << "Yes\n";

        long long op_cnt = left.sum() + down.sum();

        cout << op_cnt << "\n";

        vector<vector<vector<long long>>> bucket(sum_info.p + 1, vector<vector<long long>>(sum_info.q + 1));
        for(long long i = 0;i < n;i++) {
            bucket[a[i].p][a[i].q].push_back(i + 1);
        }

        for(long long i = 0;i <= sum_info.p; i++) {
            for(long long j = 0;j <= sum_info.q;j++) {
                auto &b = bucket[i][j];

                for(long long k = 0;k < left[{i, j}];k++) {
                    long long u = b.back();
                    b.pop_back();

                    long long v = b.back();
                    b.pop_back();

                    cout << "2 " << u << " " << v << "\n";

                    bucket[i + 1][j].push_back(min(u, v));
                }
                for(long long k = 0;k < down[{i, j}];k++) {
                    long long u = b.back();
                    b.pop_back();

                    long long v = b.back();
                    b.pop_back();

                    long long w = b.back();
                    b.pop_back();

                    cout << "3 " << u << " " << v << " " << w << "\n";

                    bucket[i][j + 1].push_back(min(u, min(v ,w)));
                }
            }
        }
    }

    return 0;
}