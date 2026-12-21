#include <bits/stdc++.h>
using namespace std;
#define int long long
#define F(i, a, b) for (int i = (a); i <= (b); i++)
#define DF(i, a, b) for (int i = (a); i >= (b); i--)
inline void chkmin(int& a, int b) { if (a > b) a = b; }
inline void chkmax(int& a, int b) { if (a < b) a = b; }

typedef pair<int, int> PII;

const int N = 1000010;

int n;
int diff[N];
vector<PII> v;

void mark(int l, int r)
{
    // cout<<"mark : "<<l<<" "<<r<<"\n";
    if (l > r) return;
    diff[l]++;
    diff[r + 1]--;
}

signed main()
{
    cin >> n;
    int x = 1, wei = 0;
    while (x < n) x <<= 1, wei++;
    int mid = n + 1 >> 1;
    DF(i, mid, 1) v.emplace_back(i, n + 1 - i);
    v.pop_back();
    v.emplace_back(1, mid);
    cout << v.size() << endl;
    for (auto [l, r] : v) cout << l << " " << r << endl;
    string s;
    cin >> s;
    F(i, 0, (int)v.size() - 1)
        if (s[i] == '1') mark(1, v[i].first - 1), mark(v[i].second + 1, n);
        else mark(v[i].first, v[i].second);
    F(i, 1, n) diff[i] += diff[i - 1];
    F(i, 1, n) if (!diff[i]) cout << i << endl;
    return 0;
}