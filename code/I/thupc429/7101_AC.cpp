#include<bits/stdc++.h>
using namespace std;
#define int long long

using P=pair<long long,long long>;

P operator-(P a,P b)
{
    return {a.first-b.first,a.second-b.second};
}

__int128 cross(P a,P b)                    //turn this into int128
{
    return (__int128)a.first*(__int128)b.second-(__int128)a.second*(__int128)b.first;
}

bool solve()
{
    P p[3],q[3],a[3],b[3];
    for(auto &[x,y]:p)
        cin>>x>>y;
    for(auto &[x,y]:q)
        cin>>x>>y;
    

    for(int i=0;i<3;i++)    //cal xiangliang
    {
        int j=(i+1)%3;
        a[i]=p[j]-p[i];
        b[i]=q[j]-q[i];
    }

    if(!is_permutation(a,a+3,b))
        return false;
    
    P u=a[0]-a[1];
    P v=a[1]-a[2];
    P d=q[0]-p[0];

    __int128 det=cross(u,v);            //also int128

    return (cross(d,v)%det==0&&cross(d,u)%det==0);
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin>>T;
    while(T--)
    {
        cout<<(solve()?"Yes\n":"No\n");
    }



    return 0;
}