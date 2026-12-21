#include <bits/stdc++.h>
using namespace std;
using uint = unsigned int;
using ll = long long;
using ull = unsigned long long;
template<class T, class U>
inline bool chmax(T& a, const U& b)
{
    return a < b ? a = b, true : false;
}
template<class T, class U>
inline bool chmin(T& a, const U& b)
{
    return a > b ? a = b, true : false;
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    if (n == 2)
    {
        cout << "1" << endl;
        cout << "1 1" << endl;
        char s;
        cin >> s;
        if (s == '0')
        {
            cout << "2" << endl;
        }
        else
        {
            cout << "1" << endl;
        }
        return 0;
    }
    if (n == 3)
    {
        cout << "2" << endl;
        cout << "1 2" << endl;
        cout << "2 3" << endl;
        string s;
        cin >> s;
        if (count(s.begin(), s.end(), '1') == 2)
        {
            cout << "2" << endl;
        }
        else if (s[0] == '1')
        {
            cout << "1" << endl;
        }
        else
        {
            cout << "3" << endl;
        }
        return 0;
    }
    int mid = (n >> 1);
    vector<pair<int, int>> res;
    res.reserve(n);
    res.emplace_back(1, mid);
    int x = n >> 1 << 1;
    for (int i = 2; i <= mid; i++)
    {
        res.emplace_back(i, x - i + 1);
    }
    if (n & 1)
    {
        res.emplace_back(1, x);
    }
    cout << res.size() << endl;
    for (auto &i : res)
    {
        cout << i.first << ' ' << i.second << endl;
    }
    string s;
    cin >> s;
    if ((n & 1) && s.back() == '0')
    {
        cout << n << endl;
        return 0;
    }
    if (n & 1)
    {
        s.pop_back();
    }
    s.insert(s.begin() + 1, '1');
    s.push_back('0');
    int k = 0;
    for (int i = 1; i <= mid; i++)
    {
        if (s[i] == '1' && s[i + 1] == '0')
        {
            k = i;
            break;
        }
    }
    if (s[0] == '0')
    {
        k = x - k + 1;
    }
    cout << k << endl;
    return 0;
}