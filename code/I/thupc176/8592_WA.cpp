#include<bits/stdc++.h>
#define N 214514
#define int long long
using namespace std;
int T;
int x[4],y[4];
int xx[4],yy[4];
int gcd;
int del[4],dell[4];
struct node{
    int x,y;
    bool operator<(const node& B)const{
        if(x==B.x) return y<B.y;
        return x<B.x;
    }
    bool operator==(const node& B)const{
        return (x==B.x)&&(y==B.y);
    }
    bool operator!=(const node& B)const{
        return (x!=B.x)||(y!=B.y);
    }
}wow[4],wow2[4],aa[4],bb[4];
void solve()
{
    for(int i=1;i<=3;i++){cin>>x[i]>>y[i];  del[i]=y[i]-x[i];}
    for(int i=1;i<=3;i++) {cin>>xx[i]>>yy[i];dell[i]=yy[i]-xx[i];}
    int flag=1;
    if(__gcd(__gcd(x[1],x[2]),x[3])!=__gcd(__gcd(xx[1],xx[2]),xx[3])) flag=0;
    if(__gcd(__gcd(y[1],y[2]),y[3])!=__gcd(__gcd(yy[1],yy[2]),yy[3])) flag=0;
    if(__gcd(__gcd(del[1],del[2]),del[3])!=__gcd(__gcd(dell[1],dell[2]),dell[3])) flag=0;
    for(int i=1;i<=3;i++)
        {
            wow[i]={x[i],y[i]};
            wow2[i]={xx[i],yy[i]};
        }
        sort(wow+1,wow+4);sort(wow2+1,wow2+4);
    for(int i=1;i<=2;i++)
    {
        aa[i]={wow[i+1].x-wow[i].x,wow[i+1].y-wow[i].y};
        bb[i]={wow2[i+1].x-wow2[i].x,wow2[i+1].y-wow2[i].y};
    }
    sort(aa+1,aa+3);sort(bb+1,bb+3);
    for(int i=1;i<=2;i++)
    {
        if(aa[i]!=bb[i]) flag=0;
    }
    for(int i=1;i<=3;i++)
    {
        if(aa[1].x+bb[2].x==0||aa[1].y+bb[2].y==0) continue;
        if(((((x[i]-xx[i])%(aa[1].x+bb[2].x))!=aa[1].x)||(((y[i]-yy[i])%(aa[1].y+bb[2].y))!=aa[1].y))&&((((x[i]-xx[i])%(aa[1].x+bb[2].x))!=aa[2].x)||(((y[i]-yy[i])%(aa[1].y+bb[2].y))!=aa[2].y))) flag=0;
    }
    if(flag) cout<<"Yes\n";
    else cout<<"No\n";
    
}
signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>T;
    //cout<<__gcd(0,0);
    while(T--)
    {
        solve();
    }

}