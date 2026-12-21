#include <iostream>
#include <vector>
#include <cstring>
#include <cstdint>
#include <algorithm>
#include <queue>
#include<cmath>
#include<numeric>
#include<map>
#include<unordered_map>
#include <random>
#include <chrono>
#include<set>
#include<string>
#include<stack>
#include<functional>
#include<bitset>
using namespace std;
#define ll long long
#define ull unsigned long long
#define int long long
#define MOD 1000000007

void solve()
{
    int t;
    cin >> t;
    vector<int>ans;
    while (t--)
    {
        string a, b;
        cin >> a >> b;
        vector<int>cnt(26);
        for (auto i : a)
        {
            cnt[i - 'a']++;
        }
        for (auto i : b)
        {
            cnt[i - 'a']--;
        }
        int ok = 1;
        for (auto i : cnt)
        {
            if (i % 2)
                ok = 0;
        }
        if (ok)
            ans.push_back(1);
        else
            ans.push_back(0);
    }
    for (auto i : ans)
        cout << i;
    cout << endl;
}

signed main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    cout.tie(nullptr);
    int T = 1;
    //cin >> T;
    while (T--)
        solve();
    return 0;
}

//#include <iostream>
//#include <vector>
//#include <cstring>
//#include <cstdint>
//#include <algorithm>
//#include <queue>
//#include<cmath>
//#include<numeric>
//#include<map>
//#include<unordered_map>
//#include <random>
//#include <chrono>
//#include<set>
//#include<string>
//#include<stack>
//#include<functional>
//#include<bitset>
//using namespace std;
//#define ll long long
//#define ull long long
//#define int long long
//#define MOD 1000000007
//int w;
//int query(int a, int b)
//{
//    //    cout << "? " << a << " " << b << endl;
//    int ans;
//    int p[4];
//    p[1] = a, p[2] = w, p[3] = b;
//    sort(p + 1, p + 4);
//    ans = gcd(p[1], p[2]) + gcd(p[2], p[3]);
//    //    cin >> ans;
//    return ans;
//}
//void solve()
//{
//    int m;
//    m = 1e6;
//    int srcm = m;
//    int l = 1, r = m;
//    while (l < r)
//    {
//        int mid = (l + r) / 2;
//        int a = query(mid, mid * 3);
//        if (a == 2 * mid)
//        {
//            if (mid * 2 <= r && query(mid * 2, mid * 2) == 4 * mid)
//            {
//                if (w != mid*2) {
//                    cout << "No\n";
//                    exit(0);
//                }
//                cout << "! " << mid * 2 << endl;
//            }
//            else if (3 * mid % 2 == 0 && query(mid * 3 / 2, mid * 3 / 2) == mid * 3)
//            {
//                if (w != mid * 3 / 2) {
//                    cout << "No\n";
//                    exit(0);
//                }
//                cout << "! " << mid * 3/2 << endl;
//            }
//            else
//            {
//                if (w != mid) {
//                    cout << "No\n";
//                    exit(0);
//                }
//                cout << "! " << mid << endl;
//            }
//            return;
//        }
//        if (a >= mid + 1)
//            r = mid - 1;
//        else
//            l = mid + 1;
//    }
//    if (w != l) {
//        cout << "No\n";
//        exit(0);
//    }
//}
//
//signed main()
//{
//    ios_base::sync_with_stdio(false);
//    cin.tie(nullptr);
//    cout.tie(nullptr);
//    for (w = 1; w <= 100000; w++)    solve();
//    return 0;
//}