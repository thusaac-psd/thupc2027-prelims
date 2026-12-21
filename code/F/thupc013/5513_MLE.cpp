#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); i++)
#define DF(i, a, b) for (int i = (a); i >= (b); i--)
inline void chkmin(int& a, int b) { if (a > b) a = b; }
inline void chkmax(int& a, int b) { if (a < b) a = b; }

typedef pair<int, int> PII;

const int N = 100, INF = 1000000000000000000LL;
const int M = 200010;

int mat[N][N], aim[N][N];
int n, a[M], h, w;
int pw2[N], pw3[N];

struct Node
{
    int a, b, c;
};

Node split(int x)
{
    Node res = {0, 0, 0};
    while (x % 2 == 0) res.a++, x /= 2;
    while (x % 3 == 0) res.b++, x /= 3;
    res.c = x;
    return res;
}

void solve()
{
    cin >> n;
    F(i, 1, n) cin >> a[i];
    memset(mat, 0, sizeof mat);
    memset(aim, 0, sizeof aim);
    unordered_map<int, set<int>> mp;
    int tmpz = -1, sum = 0;
    F(i, 1, n)
    {
        sum += a[i];
        auto [x, y, z] = split(a[i]);
        if (tmpz != -1 && z != tmpz) return cout << "No\n", void();
        tmpz = z;
        aim[x][y]++;
        mp[a[i]].insert(i);
    }
    auto [sx, sy, sz] = split(sum);
    if (tmpz != -1 && sz != tmpz) return cout << "No\n", void();
    mat[sx][sy]++;
    vector<PII> operations;
    auto split3 = [&](int a, int b)
    {
        assert(b >= 1);
        operations.emplace_back(3, pw3[b - 1] * pw2[a]);
    };
    auto split2 = [&](int a, int b)
    {
        assert(a >= 1);
        operations.emplace_back(2, pw3[b] * pw2[a - 1]);
    };
    // cout<<"mat[i][j] : \n";
    // F(i,0,7){
    //     F(j,0,7) {
    //         cout << mat[i][j]<<" ";
    //     }
    //     cout<<"\n";
    // }
    // cout<<"aim[i][j] : \n";
    // F(i,0,7){
    //     F(j,0,7) {
    //         cout << aim[i][j]<<" ";
    //     }
    //     cout<<"\n";
    // }
    // h=7,w=7;
    DF(sum, h + w, 0)
        F(i, 0, sum)
        {
            int j = sum - i;
            // cout<<"("<<i<<", "<<j<<") "<<mat[i][j]<<"\n";
            if (mat[i][j] < aim[i][j]) return cout << "No\n", void();
            int have = mat[i][j] - aim[i][j], give_left = 0, give_right = 0;
            if (!i) give_left = 0;
            else if (!j) give_left = have;
            else give_left = max(0LL, (aim[i - 1][j] - mat[i - 1][j] + 1) / 2);
            give_right = have - give_left;
            if (i) mat[i - 1][j] += 2 * give_left;
            if (j) mat[i][j - 1] += 3 * give_right;
            mat[i][j] = aim[i][j];
            while (give_left--) split2(i, j);
            while (give_right--) split3(i, j);
    //         cout<<"process ("<<i<<", "<<j<<") : \n";
    //         cout<<"mat[i][j] : \n";
    // F(i,0,7){
    //     F(j,0,7) {
    //         cout << mat[i][j]<<" ";
    //     }
    //     cout<<"\n";
    // }
        }
    F(i, 0, h) F(j, 0, w) if (mat[i][j] != aim[i][j]) return cout << "No\n", void();
    cout << "Yes\n";
    reverse(operations.begin(), operations.end());
    cout << operations.size() << "\n";
    for (auto [type, x] : operations)
    {
        assert(mp[x].size() >= type);
        cout << type << " ";
        int fir = *mp[x].begin();
        F(t, 1, type) cout << (*mp[x].begin()) << " ", mp[x].erase(mp[x].begin());
        mp[x * type].insert(fir);
        cout << "\n";
    }
}

signed main()
{
    ios::sync_with_stdio(false); cin.tie(nullptr); cout.tie(nullptr);
    pw2[0] = 1;
    F(i, 1, N - 1)
    {
        pw2[i] = pw2[i - 1] * 2;
        h = i;
        if (pw2[i] > INF) break;
    }
    pw3[0] = 1;
    F(i, 1, N - 1)
    {
        pw3[i] = pw3[i - 1] * 3;
        w = i;
        if (pw3[i] > INF) break;
    }
    int te; cin >> te;
    while (te--) solve();
    return 0;
}