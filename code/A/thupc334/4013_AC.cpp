#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace std;
#define The_only_true_wisdom_is_in_knowing_you_know_nothing_ ios::sync_with_stdio(false),cin.tie(0);
#define int long long
#define for1(i,a,b) for(int i=a;i<=b;i++)
#define rof1(i,a,b) for(int i=a;i>=b;i--)
template <typename T>
using OrderedSet = __gnu_pbds::tree<
    T, __gnu_pbds::null_type, less<T>,
    __gnu_pbds::rb_tree_tag,
    __gnu_pbds::tree_order_statistics_node_update>;
const int INF=4e18;
int cnt[50];
void solve()
{
    string s1,s2; cin>>s1>>s2;
    for1(i,0,25) cnt[i]=0;
    for1(i,0,s1.size()-1) cnt[s1[i]-'a']++;
    for1(i,0,s2.size()-1) cnt[s2[i]-'a']--;
    bool g=1;
    for1(i,0,25)
    {
        if(cnt[i]%2) {g=0;break;}
    }
    cout<<g;
}
signed main()
{
    The_only_true_wisdom_is_in_knowing_you_know_nothing_
    int T; cin>>T;
    while(T--) solve();
    return 0;
}