#include<bits/stdc++.h>
using namespace std;
#define fi first
#define se second 
#define pb push_back
int ta[128],tb[128];
string a,b;
void solve()
{
    memset(ta,0,sizeof ta);
    memset(tb,0,sizeof tb);
    cin>>a>>b;
    for(auto i:a) ta[i]^=1;
    for(auto i:b) tb[i]^=1;
    for(int i=0;i<128;i++)
        if(ta[i]!=tb[i])
        {
            cout<<0;
            return;
        }
    cout<<1;
    return;
}

signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);cout.tie(0);
    //freopen("","r",stdin);
    //freopen("","w",stdout);
    int _;cin>>_;while(_--)solve();
    return 0;
}