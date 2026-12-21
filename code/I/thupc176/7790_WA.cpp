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
};
void solve()
{
    for(int i=1;i<=3;i++){cin>>x[i]>>y[i];  del[i]=y[i]-x[i];}
    for(int i=1;i<=3;i++) {cin>>xx[i]>>yy[i];dell[i]=yy[i]-xx[i];}
    int flag=1;
    if(__gcd(__gcd(x[1],x[2]),x[3])!=__gcd(__gcd(xx[1],xx[2]),xx[3])) flag=0;
    if(__gcd(__gcd(y[1],y[2]),y[3])!=__gcd(__gcd(yy[1],yy[2]),yy[3])) flag=0;
    if(__gcd(__gcd(del[1],del[2]),del[3])!=__gcd(__gcd(dell[1],dell[2]),dell[3])) flag=0;
    int fff=0;
    for(int i=1;i<=3;i++)
    {
        node aa[4]={0},bb[4]={0};
        int cnt=0;
        for(int j=1;j<=3;j++){
            aa[j]={abs(x[j]-x[i]),abs(y[j]-y[i])};
            bb[j]={abs(xx[j]-xx[i]),abs(yy[j]-yy[i])};
        }
        sort(aa+1,aa+4);sort(bb+1,bb+4);
        int ff=1;
        for(int j=1;j<=3;j++){
            if(aa[j]!=bb[j]){
                //cout<<aa[j].x<<" "<<bb[j].x<<endl;
                ff=0;
            }
        }
        if(ff) fff=1;
    }
    if(fff==0) flag=0; 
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