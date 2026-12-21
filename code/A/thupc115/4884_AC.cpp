#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <iostream>
#include <utility>
#include <cstring>
#include <iomanip>
#include <vector>
#include <bitset>
#include <string>
#include <stack>
#include <queue>
#include <cmath>
#include <list>
#include <map>
#include <set>

#define c1(x) __builtin_popcount(x)
#define Code ios::sync_with_stdio(0);
#define by cin.tie(0);
#define ChthollyTree__ cout.tie(0);
#define uint unsigned long long
#define rep(i,l,r) for(int i=l;i<=r;i++)
#define per(i,l,r) for(int i=r;i>=l;i--)
#define lowbit(x) x&-x
#define int long long
#define i128 __int128
#define pb push_back
#define ri register
#define il inline
#define db double

using namespace std;

typedef pair<int,int> pii;
typedef pair<db,db> pdd;

template<class T>
void read(T &a,bool f=0,char ch=getchar())
{
    for(a=0;ch<'0'||ch>'9';ch=getchar()) ch=='-' ?f=1:0;
    for(;ch>='0'&&ch<='9';ch=getchar()) a=(a<<3)+(a<<1)+(ch-'0');
    a=f?-a:a;
}

template<class T,class... Y>
void read(T &t,Y &... a)
{
    read(t);read(a...);
}

void solve()
{
    string s,t;
    cin>>s>>t;
    int cnts[26],cntt[26];
    rep(i,0,25) cntt[i]=cnts[i]=0;
    rep(i,0,s.size()-1) cnts[s[i]-'a']++;
    rep(i,0,t.size()-1) cntt[t[i]-'a']++;
    rep(i,0,25) if(cntt[i]%2!=cnts[i]%2) {cout<<"0";return;}
    cout<<"1";
}

signed main()
{
    Code by ChthollyTree__
    int T;
    cin>>T;
    while(T--) solve();
    return 0;
}