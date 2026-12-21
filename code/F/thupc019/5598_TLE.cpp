#include <bits/stdc++.h>
using namespace std;

using ll = long long;

const int N = 2e5 + 5, M = 70;

int n, c[M][M], C[M][M], A[M][M], B[M][M];
vector<int> id[M][M];
ll a[N];

int cnt2(int x) { int c = 0; while (x % 2 == 0) x /= 2, c++; return c; }
int cnt3(int x) { int c = 0; while (x % 3 == 0) x /= 3, c++; return c; }

void solve() {
    scanf("%d", &n);
    ll S = 0;
    for (int i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
        S += a[i];
    }

    for (int i = 1; i <= n; i++)
        if (S % a[i] != 0) {
            puts("No");
            return;
        }
    
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            c[i][j] = A[i][j] = B[i][j] = C[i][j] = 0, id[i][j].clear();
    for (int i = 1; i <= n; i++) {
        ll k = S / a[i];
        int x = cnt2(k), y = cnt3(k);
        while (k % 2 == 0) k /= 2;
        while (k % 3 == 0) k /= 3;
        if (k > 1) {
            puts("No");
            return;
        }
        c[x][y]++, C[x][y]++;
        id[x][y].push_back(i);
        // printf("%d %d %d\n", i, x, y);
    }

    for (int i = 0; i < M - 2; i++) {
        for (int j = M - 2; j >= 0; j--) {
            c[i][j] -= A[i][j] * 2;
            c[i][j] += B[i][j + 1];
            if (i == 0 && j == 0) {
                if (!c[i][j]) A[i + 1][j] = 1;
                break;
            }
            // cout << i << ' ' << j << ' ' << c[i][j] << ' ' << A[i][j] << ' ' << B[i][j + 1] << '\n';
            int K = c[i][j];
            if (K < 0) A[i + 1][j] = -K;
            else A[i + 1][j] = (3 - K % 3) % 3;
            K += A[i + 1][j];
            if (K > n || A[i + 1][j] > n) {
                puts("No");
                return ;
            }
            B[i][j] = K / 3;
        }
    }
    for (int i = M - 1; i >= 0; i--)
        for (int j = M - 1; j >= 0; j--) {
            if (i == 0 && j == 0) break;
            // cout << i << ' ' << j << ' ' << C[i][j] << ' ' << A[i][j] << ' ' << B[i][j] << '\n';
            if (C[i][j] != A[i][j] * 2 + B[i][j] * 3) {
                puts("No");
                return ;
            }
            if (i > 0) C[i - 1][j] += A[i][j];
            if (j > 0) C[i][j - 1] += B[i][j];
        }
    puts("Yes");
    int cnt = 0;
    for (int i = 0; i < M; i++)
        for (int j = 0; j < M; j++)
            cnt += A[i][j] + B[i][j];
    printf("%d\n", cnt);
    for (int i = M - 1; i >= 0; i--)
        for (int j = M - 1; j >= 0; j--) {
            if (i == 0 && j == 0) break;
            sort(id[i][j].begin(), id[i][j].end());
            while (A[i][j]--) {
                int x = id[i][j].back(); id[i][j].pop_back();
                int y = id[i][j].back(); id[i][j].pop_back();
                printf("%d %d %d\n", 2, y, x);
                id[i - 1][j].push_back(y);
            }
            while (B[i][j]--) {
                int x = id[i][j].back(); id[i][j].pop_back();
                int y = id[i][j].back(); id[i][j].pop_back();
                int z = id[i][j].back(); id[i][j].pop_back();
                printf("%d %d %d %d\n", 3, z, y, x);
                id[i][j - 1].push_back(z);
            }
        }
}

int main() {
    int T; scanf("%d", &T);
    while (T--) solve();
    return 0;
}

/*
转化为格点状物
Then?
反向考虑!
贪心的把数往前放!
*/