#include <bits/stdc++.h>
using namespace std;
template <typename T>
inline void _db(T x) { cerr << " {" << x << "}"; }
template <typename T, typename... Args>
inline void _db(T x, Args... temps) { _db(x), _db(temps...); }
#define de(...) cerr << "(l" << __LINE__ << ") " << #__VA_ARGS__ << " =", _db(__VA_ARGS__), cerr << endl
#define endl '\n'
const int N = 1e5 + 5;
typedef long long ll;

string a, b;
void Main()
{
    cin >> a >> b;
    map<char, int> mpa, mpb;
    set<char> st;
    for (auto x : a)
    {
        mpa[x]++;
        st.emplace(x);
    }
    for (auto x : b)
    {
        mpb[x]++;
        st.emplace(x);
    }
    for (auto x : st)
    {
        if ((mpa[x] - mpb[x]) & 1)
        {
            return cout << "0", void();
        }
    }
    cout << "1";
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int TaskCnt = 1;
    cin >> TaskCnt;
    while (TaskCnt--)
        Main();

    return 0;
}