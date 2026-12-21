#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 114;
const int L = 70;
int T, n, a[N];

int GCD(int a, int b)
{
    if(b == 0)
        return a;
    return GCD(b, a % b);
}

void no()
{
    cout << "No\n";
}

struct node
{
    int a = 0, b = 0, c = 0;
    explicit node() = default;
    explicit node(int _a, int _b, int _c) : a(_a), b(_b), c(_c) {}
};

vector <int> tb[L][L];
vector <node> op;
vector <pair <int, int> > st;

void clearst(int x)
{
    if(st.size() == 0)
        return;
    vector <pair <int, int> > tmp;
    tmp.clear();
    while(st.size() >= 3)
    {
        int p1 = st.back().first;
        st.pop_back();
        int p2 = st.back().first;
        st.pop_back();
        int p3 = st.back().first;
        int cur = st.back().second;
        st.pop_back();
        op.emplace_back(p3, p2, p1);
        tmp.push_back({min(p1, min(p2, p3)), cur + 1});
        if(st.back().second == tmp.back().second)
        {
            for(auto i : tmp)
                st.push_back(i);
            tmp.clear();
        }
    }
    int p1 = st[0].first;
    int p2 = st[1].first;
    op.emplace_back(p1, p2, 0);
    tb[x + 1][st[0].second].push_back(min(p1, p2));
    st.clear();
}

void solve()
{
    op.clear(), st.clear();
    for(int i = 0; i <= 60; i = i + 1)
        for(int j = 0; j <= 40; j = j + 1)
            tb[i][j].clear();
    cin >> n;
    for(int i = 1; i <= n; i = i + 1)
        cin >> a[i];
    int G = GCD(a[1], a[2]);
    for(int i = 3; i <= n; i = i + 1)
        G = GCD(G, a[i]);
    for(int i = 1; i <= n; i = i + 1)
        a[i] /= G;
    int m2 = 0, m3 = 0;
    for(int i = 1; i <= n; i = i + 1)
    {
        int p2 = 0, p3 = 0, b = a[i];
        while(b % 2 == 0)
            b /= 2, p2 ++;
        while(b % 3 == 0)
            b /= 3, p3 ++;
        if(b != 1)
            return no();
        m2 = max(m2, p2);
        m3 = max(m3, p3);
        tb[p2][p3].push_back(i);
    }
    for(int i = 0; i < m2; i = i + 1)
    {
        int cnt = 0;
        for(int j = m3; j >= 0; j = j - 1)
        {
            cnt *= 3;
            int sz = tb[i][j].size();
            // cout << i << " " << j << " " << cnt << " " << sz << " !!\n";
            if(cnt > n)
                return no();
            if(sz < cnt)
            {
                cnt -= sz;
                for(auto k : tb[i][j])
                    st.push_back({k, j});
            }
            else
            {
                for(int k = 0; k < cnt; k = k + 1)
                    st.push_back({tb[i][j][k], j});
                clearst(i);
                int cur = cnt;
                cnt = 0;
                for(int k = cur; k < sz; k = k + 2)
                {
                    if(k + 1 < sz)
                        op.emplace_back(tb[i][j][k], tb[i][j][k + 1], 0),
                        tb[i + 1][j].push_back(min(tb[i][j][k], tb[i][j][k + 1]));
                    else
                        st.push_back({tb[i][j][k], j}), cnt = 1;
                }
            }
        }
        if(cnt)
            return no();
    }
    // cout << " ?\n";
    for(int j = 0; j < m3; j = j + 1)
    {
        int sz = tb[m2][j].size();
        if(sz % 3 != 0)
            return no();
        for(int k = 0; k < sz; k = k + 3)
        {
            op.emplace_back(tb[m2][j][k], tb[m2][j][k + 1], tb[m2][j][k + 2]);
            tb[m2][j + 1].push_back(min(tb[m2][j][k], min(tb[m2][j][k + 1], tb[m2][j][k + 2])));
        }
    }
    vector <int> tmp = tb[m2][m3];
    while(tmp.size() % 2 == 0)
    {
        vector <int> ttmp;
        ttmp.clear();
        for(int i = 0; i < tmp.size(); i = i + 2)
            op.emplace_back(tmp[i], tmp[i + 1], 0),
            ttmp.push_back(min(tmp[i], tmp[i + 1]));
        tmp = ttmp;
    }
    while(tmp.size() % 3 == 0)
    {
        vector <int> ttmp;
        ttmp.clear();
        for(int i = 0; i < tmp.size(); i = i + 3)
            op.emplace_back(tmp[i], tmp[i + 1], tmp[i + 2]),
            ttmp.push_back(min(tmp[i], min(tmp[i + 1], tmp[i + 2])));
        tmp = ttmp;
    }
    if(tmp.size() != 1)
        return no();
    cout << "Yes\n";
    cout << op.size() << "\n";
    for(auto i : op)
    {
        if(i.c == 0)
            cout << "2 " << min(i.a, i.b) << " " << max(i.a, i.b) << "\n";
        else
        {
            int tmp[3] = {i.a, i.b, i.c};
            sort(tmp, tmp + 3);
            cout << "3 " << tmp[0] << " " << tmp[1] << " " << tmp[2] << "\n";
        }
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0), cout.tie(0);
    cin >> T;
    while(T --)
        solve();
    return 0;
}

/*
1
8
1 1 1 2 2 2 3 6
*/