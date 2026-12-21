/**************************************************
 * Author:  Zero_Hikari
 * Date:    2026-12-13 14:47:59 (周日)
 * 生きることは素晴らしいだって
 * みんななかよくプレイしましょう!
 ***************************************************/
#include <bits/stdc++.h>
using namespace std;
constexpr double eps = 1e-8;
#define LOCAL_DEBUG // OJ提交注释掉这一行
#define int long long //感觉不太对的时候取消注释
#ifdef LOCAL_DEBUG
#define dbg(...) cerr << "DEBUG: [" << #__VA_ARGS__ << "] = [", _print(__VA_ARGS__)
void _print() { cerr << "]\n"; }
template <typename T, typename... V>
void _print(T t, V... v)
{
    cerr << t;
    if (sizeof...(v))
        cerr << ", ";
    _print(v...);
}
#else
#define dbg(...) ;
#endif
/**************************************************
* 检查你的输出格式
* 检查你的循环变量
* 检查你的边界条件
* 检查代码执行顺序
* 检查你他妈变量名到底写的对不对
* 检查你他妈变量名到底写的对不对
* 检查你他妈变量名到底写的对不对
***************************************************/
using ll = long long;
using i64= long long;
using i128= __int128;
using ld = long double;
using vi = vector<int>;
using pii = pair<int,int>;
using Matrix = vector<vector<int>>;
constexpr int mod = 998244353;

void solve(){
    string s,t;
    cin >> s  >> t;
    vector<int> a(26);
    for(auto c : s){
        a[c-'a']++;
    }
    for(auto c : t){
        a[c-'a']--;
    }
    for(auto c : a){
        c = abs(c);
        if(c  &1){
            cout << 0;
            return;
        }
    }
    cout << 1;

}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T = 1;
    cin >> T;
    while (T--)
    {
        solve();
    }

    return 0;
}
