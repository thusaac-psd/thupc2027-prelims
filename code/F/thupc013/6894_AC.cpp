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
vector<int> mp[N][N];
int need[N];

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

int vec[3];

void solve()
{
    cin >> n;
    F(i, 1, n) cin >> a[i];
    int tmpz = -1, sum = 0;
    F(i, 1, n) sum += a[i];
    auto [sx, sy, sz] = split(sum);
    F(i, 0, sx) F(j, 0, sy)
    {
        aim[i][j] = mat[i][j] = 0;
        mp[i][j].clear();
    }
    
    F(i, 1, n)
    {
        auto [x, y, z] = split(a[i]);
        if (tmpz != -1 && z != tmpz) return cout << "No\n", void();
        tmpz = z;
        aim[x][y]++;
        if (x > sx || y > sy) return cout << "No\n", void();
        mp[x][y].push_back(i);
    }
    if (tmpz != -1 && sz != tmpz) return cout << "No\n", void();
    mat[sx][sy]++;
    vector<Node> operations;
    auto split3 = [&](int a, int b)
    {
        operations.push_back({3, a, b - 1});
    };
    auto split2 = [&](int a, int b)
    {
        operations.push_back({2, a - 1, b});
    };
    DF(j, sy, 0)
    {
        int rem = 0;
        F(i, 0, sx) 
        {
            need[i] = rem + 1 >> 1;
            rem = max(0LL, aim[i][j] + need[i] - mat[i][j]);
        }
        if (rem > 0) return cout << "No\n", void();
        DF(i, sx, 0)
        {
            if (mat[i][j] < aim[i][j]) return cout << "No\n", void();
            int have = mat[i][j] - aim[i][j], give_left = need[i], give_right = have - give_left;
            if (give_right < 0) return cout << "No\n", void();
            if (!j && give_right) return cout << "No\n", void();
            if (i) mat[i - 1][j] += give_left << 1;
            if (j) mat[i][j - 1] += 3 * give_right;
            mat[i][j] = aim[i][j];
            while (give_left--) split2(i, j);
            while (give_right--) split3(i, j);
        }
    }
    F(i, 0, sx) F(j, 0, sy) if (mat[i][j] != aim[i][j]) return cout << "No\n", void();
    cout << "Yes\n";
    reverse(operations.begin(), operations.end());
    cout << operations.size() << "\n";
    for (auto [type, x, y] : operations)
    {
        cout << type << " ";
        F(t, 1, type)
        {  
            vec[t - 1] = mp[x][y].back();
            mp[x][y].pop_back();
        }
        if (type == 2)
        {
            if (vec[0] > vec[1]) swap(vec[0], vec[1]);
        }
        else
        {
            if (vec[0] > vec[1]) swap(vec[0], vec[1]);
            if (vec[1] > vec[2]) swap(vec[1], vec[2]);
            if (vec[0] > vec[1]) swap(vec[0], vec[1]);
        }
        F(t, 0, type - 1) cout << vec[t] << " ";
        cout << "\n";
        mp[x + (type == 2)][y + (type == 3)].push_back(vec[0]);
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
    // cout<<"h = "<<h<<", w = "<<w<<"\n";
    int te; cin >> te;
    while (te--) solve();
    return 0;
}