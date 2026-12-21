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
void solve()
{
    int x[10],y[10];
    for1(i,1,6) cin>>x[i]>>y[i];
    int len2[10],li=0;
    for1(i,1,2)
    {
        for1(j,i+1,3)
        {
            len2[++li]=(x[j]-x[i])*(x[j]-x[i])+(y[j]-y[i])*(y[j]-y[i]);
        }
    }
    for1(i,4,5)
    {
        for1(j,i+1,6)
        {
            len2[++li]=(x[j]-x[i])*(x[j]-x[i])+(y[j]-y[i])*(y[j]-y[i]);
        }
    }
    // for1(i,1,6) cout<<len2[i]<<" "; cout<<endl;
    sort(len2+1,len2+3+1),sort(len2+4,len2+6+1);
    // for1(i,1,6) cout<<len2[i]<<" "; cout<<endl;
    for1(i,1,3) if(len2[i]!=len2[i+3]) {cout<<"No"<<endl; return;}
    int m[5],n[5];
    m[1]=x[2]-x[1]+x[3]-x[1],n[1]=y[2]-y[1]+y[3]-y[1];
    m[2]=x[1]-x[2]+x[3]-x[2],n[2]=y[1]-y[2]+y[3]-y[2];
    // cout<<m[1]<<" "<<n[1]<<" "<<m[2]<<" "<<n[2]<<endl;
    bool g=0;
    for1(i,1,3)
    {
        int u=x[i+3]-x[i],v=y[i+3]-y[i];
        int A=m[1]*n[2]-m[2]*n[1],k1=u*n[2]-m[2]*v,k2=m[1]*v-u*n[1];
        if(k1%A||k2%A) {g=1;break;}
        // cout<<k1/A<<" "<<k2/A<<endl;
    }
    if(g) cout<<"No"<<endl;
    else cout<<"Yes"<<endl;
}
signed main()
{
    The_only_true_wisdom_is_in_knowing_you_know_nothing_
    int T; cin>>T;
    while(T--) solve();
    return 0;
}