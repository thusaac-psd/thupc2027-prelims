#include <bits/stdc++.h>
using namespace std;
typedef unsigned int uint;
typedef long long ll;
typedef unsigned long long ull;
typedef long double ld;
typedef __int128 lll;
typedef __float128 lld;
typedef pair <int, int> pii;
typedef pair <ll, ll> pll;
const int MOD = 998244353;
#define len(x) ((int)x.size())
#define all(x) x.begin(), x.end()
#define rall(x) x.rbegin(), x.rend()
template <typename T> using maxpq = priority_queue<T>;
template <typename T> using minpq = priority_queue<T, vector<T>, greater<T>>;

#define NO { cout << "No" << "\n"; return ;}

ll p2[65], p3[65];

int n;
ll a[200005];

ll val[65][65];
ll cnt[65][65];
vector <int> bkt[65][65];

ll p[65][65], q[65][65];

void solve(int tid){
    cin >> n;
    for (int i = 0; i < n; i++) cin >> a[i];

    ll S = accumulate(a, a + n, 0ll);

    ll x = S;
    int A = 0, B = 0;
    while (x % 2 == 0){
        A++;
        x /= 2;
    }
    while (x % 3 == 0){
        B++;
        x /= 3;
    }
    for (int i = 0; i < n; i++){
        if (a[i] % x != 0) NO;
        a[i] /= x;
    }
    S /= x;

    p2[0] = 1;
    for (int i = 1; i <= A; i++) p2[i] = p2[i - 1] * 2;
    p3[0] = 1;
    for (int i = 1; i <= B; i++) p3[i] = p3[i - 1] * 3;

    map <ll, pii> pos;
    for (int i = 0; i <= A; i++){
        for (int j = 0; j <= B; j++){
            val[i][j] = p2[i] * p3[j];
            bkt[i][j].clear();
            pos[val[i][j]] = {i, j};
            cnt[i][j] = 0;
        }
    }

    for (int i = 0; i < n; i++){
        if (pos.find(a[i]) == pos.end()) NO;
        auto [x, y] = pos[a[i]];
        bkt[x][y].push_back(i);
        cnt[x][y]++;
    }

    // for (int i = 0; i <= A; i++){
    //     for (int j = 0; j <= B; j++){
    //         cerr << cnt[i][j] << ' ';
    //     }
    //     cerr << endl;
    // }

    for (int i = 0; i <= A; i++){
        for (int j = 0; j <= B; j++){
            p[i][j] = q[i][j] = 0;
        }
    }

    for (int i = A; i >= 0; i--){
        for (int j = 0; j < B; j++){
            cnt[i][j] -= p[i][j] * 2;
            if (cnt[i][j] < 0){
                ll d = -cnt[i][j];
                if (d > n) NO;
                if (i == 0) NO;
                p[i - 1][j] += d;
                cnt[i][j] += d;
            }
            if (cnt[i][j] % 3 != 0){
                int d = 3 - cnt[i][j] % 3;
                if (i == 0) NO;
                p[i - 1][j] += d;
                cnt[i][j] += d;
            }
            q[i][j] += cnt[i][j] / 3;
            cnt[i][j] = 0;
            cnt[i][j + 1] += q[i][j];
        }
    }

    for (int i = 0; i < A; i++){
        if (cnt[i][B] % 2 != 0) NO;
        p[i][B] += cnt[i][B] / 2;
        cnt[i][B] = 0;
        cnt[i + 1][B] += p[i][B];
    }

    vector <tuple <int, int, int, int>> ops;

    for (int i = 0; i <= A; i++){
        for (int j = 0; j <= B; j++){
            int c = 0;
            while (p[i][j]--){
                ops.push_back({2, bkt[i][j][c], bkt[i][j][c + 1], -1});
                bkt[i + 1][j].push_back(min(bkt[i][j][c], bkt[i][j][c + 1]));
                c += 2;
            }
            while (q[i][j]--){
                ops.push_back({3, bkt[i][j][c], bkt[i][j][c + 1], bkt[i][j][c + 2]});
                bkt[i][j + 1].push_back(min({bkt[i][j][c], bkt[i][j][c + 1], bkt[i][j][c + 2]}));
                c += 3;
            }
        }
    }
    cout << "Yes" << "\n";
    cout << len(ops) << "\n";
    for (auto [a, b, c, d]: ops){
        if (a == 2) cout << a << ' ' << b + 1 << ' ' << c + 1 << "\n";
        else cout << a << ' ' << b + 1 << ' ' << c + 1 << ' ' << d + 1 << "\n";
    }
}

int main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    
    int t; cin >> t;
    for (int i = 0; i < t; i++) solve(i);
    return 0;
}