#include<bits/stdc++.h>
using namespace std;

const int MAXN = 100;

int t, n, mx, my;
long long a, s;

vector<int> pos[MAXN][MAXN];
vector<int> op_type;
vector<array<int, 3>> op_args;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> t;
    while (t--) {
        cin >> n;
        mx = my = 0;
        s = 0;

        for (int i = 0; i < MAXN; i++)
            for (int j = 0; j < MAXN; j++)
                pos[i][j].clear();

        op_type.clear();
        op_args.clear();

        bool base_ok = true;
        long long base_val = -1;
        bool overflow = false;

        for (int i = 1; i <= n; i++) {
            cin >> a;
            int x = 0, y = 0;

            while (a % 2 == 0) {
                a /= 2;
                x++;
            }
            while (a % 3 == 0) {
                a /= 3;
                y++;
            }

            if (i == 1) base_val = a;
            else if (a != base_val) base_ok = false;

            if (x < MAXN && y < MAXN)
                pos[x][y].push_back(i);

            long long ss = 1;
            for (int k = 0; k < x; k++) {
                if (ss > (long long)1e18 / 2) {
                    overflow = true;
                    break;
                }
                ss *= 2;
            }
            if (overflow) break;

            for (int k = 0; k < y; k++) {
                if (ss > (long long)1e18 / 3) {
                    overflow = true;
                    break;
                }
                ss *= 3;
            }
            if (overflow) break;

            s += ss;
            if (s > (long long)1e18) {
                overflow = true;
                break;
            }
        }

        if (overflow || !base_ok) {
            cout << "No\n";
            continue;
        }

        while (s % 2 == 0) {
            s /= 2;
            mx++;
        }
        while (s % 3 == 0) {
            s /= 3;
            my++;
        }

        if (s != 1) {
            cout << "No\n";
            continue;
        }

        if (mx >= MAXN || my >= MAXN) {
            cout << "No\n";
            continue;
        }

        bool coord_ok = true;
        for (int i = 0; i < MAXN; i++)
            for (int j = 0; j < MAXN; j++)
                if (!pos[i][j].empty() && (i > mx || j > my))
                    coord_ok = false;

        if (!coord_ok) {
            cout << "No\n";
            continue;
        }

        bool ok = true;

        for (int sum = 0; sum <= mx + my && ok; sum++) {
            for (int x = 0; x <= mx && x <= sum && ok; x++) {
                int y = sum - x;
                if (y < 0 || y > my) continue;
                if (pos[x][y].empty()) continue;

                long long c = (long long)pos[x][y].size();

                if (x == mx && y == my) {
                    if (c != 1) ok = false;
                    continue;
                }

                // 只能 2 合并
                if (y == my) {
                    if (c % 2 != 0) {
                        ok = false;
                        break;
                    }
                    long long t2 = c / 2;
                    for (long long k = 0; k < t2; k++) {
                        int i1 = pos[x][y].back(); pos[x][y].pop_back();
                        int i2 = pos[x][y].back(); pos[x][y].pop_back();
                        int arr[2] = {i1, i2};
                        sort(arr, arr + 2);
                        op_type.push_back(2);
                        op_args.push_back({arr[0], arr[1], 0});
                        pos[x + 1][y].push_back(arr[0]);
                    }
                    continue;
                }

                // 只能 3 合并
                if (x == mx) {
                    if (c % 3 != 0) {
                        ok = false;
                        break;
                    }
                    long long t3 = c / 3;
                    for (long long k = 0; k < t3; k++) {
                        int i1 = pos[x][y].back(); pos[x][y].pop_back();
                        int i2 = pos[x][y].back(); pos[x][y].pop_back();
                        int i3 = pos[x][y].back(); pos[x][y].pop_back();
                        int arr[3] = {i1, i2, i3};
                        sort(arr, arr + 3);
                        op_type.push_back(3);
                        op_args.push_back({arr[0], arr[1], arr[2]});
                        pos[x][y + 1].push_back(arr[0]);
                    }
                    continue;
                }

                long long t3 = 0, t2 = 0;
                int r = (int)(c % 3);

                if (r == 0) {
                    t3 = c / 3;
                } else if (r == 1) {
                    if (c == 1) {
                        ok = false;
                        break;
                    }
                    t3 = (c - 4) / 3;
                    t2 = 2;
                } else {
                    t3 = (c - 2) / 3;
                    t2 = 1;
                }

                // 3 合并
                for (long long k = 0; k < t3; k++) {
                    int i1 = pos[x][y].back(); pos[x][y].pop_back();
                    int i2 = pos[x][y].back(); pos[x][y].pop_back();
                    int i3 = pos[x][y].back(); pos[x][y].pop_back();
                    int arr[3] = {i1, i2, i3};
                    sort(arr, arr + 3);
                    op_type.push_back(3);
                    op_args.push_back({arr[0], arr[1], arr[2]});
                    pos[x][y + 1].push_back(arr[0]);
                }

                // 2 合并
                for (long long k = 0; k < t2; k++) {
                    int i1 = pos[x][y].back(); pos[x][y].pop_back();
                    int i2 = pos[x][y].back(); pos[x][y].pop_back();
                    int arr[2] = {i1, i2};
                    sort(arr, arr + 2);
                    op_type.push_back(2);
                    op_args.push_back({arr[0], arr[1], 0});
                    pos[x + 1][y].push_back(arr[0]);
                }

                if (!pos[x][y].empty()) {
                    ok = false;
                    break;
                }
            }
        }

        if (ok) {
            if (pos[mx][my].size() != 1) ok = false;

            int remain = 0;
            for (int i = 0; i < MAXN; i++)
                for (int j = 0; j < MAXN; j++)
                    if (!(i == mx && j == my))
                        remain += (int)pos[i][j].size();

            if (remain != 0) ok = false;
        }

        if (ok) {
            cout << "Yes\n";
            for (int i = 0; i < (int)op_type.size(); i++) {
                if (op_type[i] == 2) {
                    cout << 2 << ' ' << op_args[i][0] << ' ' << op_args[i][1] << '\n';
                } else {
                    cout << 3 << ' ' << op_args[i][0] << ' ' << op_args[i][1] << ' ' << op_args[i][2] << '\n';
                }
            }
        } else {
            cout << "No\n";
        }
    }

    return 0;
}