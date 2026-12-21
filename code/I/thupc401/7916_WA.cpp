#include<bits/stdc++.h>
#define ll long long
#define pi pair
#define fi first
#define se second
using namespace std;

const ll mod=3;
const ll N=1000005;

pi<ll,ll>a[4],b[4];
int p[10][5]={{1,2,3},{1,3,2},{2,1,3},{2,3,1},{3,2,1},{3,1,2}};
bool check(){
    int flag=1;
    for(int i=0;i<6;i++){
        int fl=1;
        if(a[1].fi-a[2].fi!=a[p[i][0]].fi-a[p[i][1]].fi)fl=0;
        if(a[1].se-a[2].se!=a[p[i][0]].se-a[p[i][1]].se)fl=0;
        if(a[1].fi-a[3].fi!=a[p[i][0]].fi-a[p[i][2]].fi)fl=0;
        if(a[1].se-a[3].se!=a[p[i][0]].se-a[p[i][2]].se)fl=0;
        if(fl)flag=0;
    }
    
    if(flag)return 0;
    int ix=(a[2].fi-a[1].fi);
    int iy=(a[2].se-a[1].se);
    int jx=(a[3].fi-a[1].fi);
    int jy=(a[3].se-a[1].se);
    int d=ix*jy-iy*jx;
    for(int i=1;i<=3;i++){
        pi<ll,ll>c={b[i].fi-a[1].fi,b[i].se-a[1].se};
        int x=c.fi*jy-c.se*jx;
        int y=-c.fi*iy+c.se*ix;
        if(x%d||y%d)return 0;
        //cout<<((y-x)%mod+mod)%mod<<" ";
        if(((y-x)%mod+mod)%mod!=(4-i)%mod)return 0;
    }
    return 1;
}
void sol(){
    for(int i=1;i<=3;i++)cin>>a[i].fi>>a[i].se;
    for(int i=1;i<=3;i++)cin>>b[i].fi>>b[i].se;
    if(check()){
        cout<<"Yes\n";
        return ;
    }
    b[1].fi=b[2].fi+b[3].fi-b[1].fi;
    b[1].se=b[2].se+b[3].se-b[1].se;
    if(check()){
        cout<<"Yes\n";
        return ;
    }
    cout<<"No\n";
}
int main(){
    int ttt=1;
    cin>>ttt;
    while(ttt--)sol();
    return 0;
}