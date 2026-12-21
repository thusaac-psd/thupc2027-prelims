#include<iostream>
#include<string>
#include<queue>
#include<map>
#include<vector>
#include<algorithm>
#include<stack>
#include<set>
#include<unordered_map>
#include<unordered_set>
#include<iterator>
#include<numeric>
#include<ctime>
#include<stdlib.h>
#include<functional>
#include<iomanip>
#include<math.h>
//#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;
using ull = unsigned long long;
const int M = 1e9 + 7;
string res;
void solve()
{
    string A, B;
    cin >> A >> B;
    vector<int>cnta(26), cntb(26);
    for (char& c : A)cnta[c - 'a']++;
    for (char& c : B)cntb[c - 'a']++;
    for (int i = 0;i < 26;i++)
    {
        if (cnta[i] % 2 != cntb[i] % 2)
        {
            res += '0';
            return;
        }
    }
    res += '1';
}
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    //srand((unsigned)time(NULL));
    int t = 1;
    cin >> t;
    while (t--)solve();
    cout << res;
    return 0;
}