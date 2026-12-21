#include<bits/stdc++.h>

using namespace std;

#define int long long

#define rp(i,j,k) for(int i=(j);i<=(k);i++)
#define pr(i,j,k) for(int i=(j);i>=(k);i--)
#define pii pair<int,int>
#define mp make_pair
#define eb emplace_back
#define fi first
#define se second
#define vi vector<int>
#define sz(x) ((int)(x).size())
#define ll long long
void gmax(int &x,int y){x=max(x,y);}
void gmin(int &x,int y){x=min(x,y);}

#ifdef DEBUG
#define debug(x) cerr<<#x<<" = "<<(x)<<"\n";
#else
#define debug(x) 0
#endif

int num=0;
pii a1,a2,a3,b1,b2,b3;
pii c1,c2,c3,d1,d2,d3,e1,e2,e3;

bool check(pii a1,pii a2,pii a3){
    int sum=0;
    if(!(a1<=a2&&a1<=a3)){sum++;pii t=a3;a3=a2;a2=a1;a1=t;}
    if(!(a1<=a2&&a1<=a3)){sum++;pii t=a3;a3=a2;a2=a1;a1=t;}
    if(b2.fi-b1.fi!=a2.fi-a1.fi)return false;
    if(b2.se-b1.se!=a2.se-a1.se)return false;
    if(b3.fi-b1.fi!=a3.fi-a1.fi)return false;
    if(b3.se-b1.se!=a3.se-a1.se)return false;
    pii d1=mp(b1.fi-a1.fi,b1.se-a1.se);
    pii d2=mp(a2.fi-a1.fi,a2.se-a1.se);
    pii d3=mp(a3.fi-a1.fi,a3.se-a1.se);
    int x=d1.se*d3.fi-d1.fi*d3.se;
    if(x%(d2.se*d3.fi-d2.fi*d3.se))return false;
    int y=d1.se*d2.fi-d1.fi*d2.se;
    if(y%(d3.se*d2.fi-d3.fi*d2.se))return false;
    x/=(d2.se*d3.fi-d2.fi*d3.se);
    y/=(d3.se*d2.fi-d3.fi*d2.se);
    int all=num-sum+x-y;
    all=(all%3+3)%3;
    return all==0;
}

void solve(){
    cin>>a1.fi>>a1.se>>a2.fi>>a2.se>>a3.fi>>a3.se;
    cin>>b1.fi>>b1.se>>b2.fi>>b2.se>>b3.fi>>b3.se;
    num=0;
    if(!(b1<=b2&&b1<=b3)){num++;pii t=b3;b3=b2;b2=b1;b1=t;}
    if(!(b1<=b2&&b1<=b3)){num++;pii t=b3;b3=b2;b2=b1;b1=t;}
    c1=d1=e1=a1;
    c2=d2=e2=a2;
    c3=d3=e3=a3;
    c1={a2.fi+a3.fi-a1.fi,a2.se+a3.se-a1.se};
    d2={a1.fi+a3.fi-a2.fi,a1.se+a3.se-a2.se};
    e3={a1.fi+a2.fi-a3.fi,a1.se+a2.se-a3.se};
    if(check(a1,a2,a3))cout<<"Yes\n";
    else if(check(c1,c2,c3))cout<<"Yes\n";
    else if(check(d1,d2,d3))cout<<"Yes\n";
    else if(check(e1,e2,e3))cout<<"Yes\n";
    else cout<<"No\n";
    return ;
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int _=1;cin>>_;
    while(_-->0)solve();
    return 0;
}