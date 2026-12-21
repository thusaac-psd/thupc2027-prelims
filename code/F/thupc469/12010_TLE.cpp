#include<bits/stdc++.h>
using namespace std;
namespace{
//=======================
using ll=long long;
const ll MXN=2e5+5;
ll n,X,Y;
vector<ll>pos[100][100];
ll b[MXN],a[100][100],sum,GCD;
struct Event{
    ll x,y,cnt;
};
void run(){
    vector<Event>ev;
    cin>>n;
    sum=GCD=0;
    for(int i=1;i<=n;i++){
        cin>>b[i];
        GCD=gcd(b[i],GCD);
    }
    sum=0;
    for(int i=1;i<=n;i++){
        b[i]/=GCD;
        sum+=b[i];
    }
    X=0;Y=0;
    ll tmp=sum;
    while(tmp%2==0)X++,tmp>>=1;
    while(tmp%3==0)Y++,tmp/=3;
    if(tmp!=1){
        cout<<"No\n";
        return;
    }
    for(int i=0;i<=X;i++){
        for(int j=0;j<=Y;j++){
            a[i][j]=0;
            pos[i][j].clear();
        }
    }
    for(int i=1;i<=n;i++){
        ll p=b[i];
        ll x=X,y=Y;
        while(p%2==0)x--,p>>=1;
        while(p%3==0)y--,p/=3;
        if(p!=1){
            cout<<"No\n";
            return;
        }
        // cerr<<x<<' '<<y<<'\n';
        a[x][y]++;
        pos[x][y].push_back(i);
    }
    // for(ll i=0;i<=X;i++){
    //     for(ll j=0;j<=Y;j++)cerr<<a[i][j]<<' ';
    //     cerr<<'\n';
    // }
    for(int i=X;i>0;i--){
        vector<Event>tev;
        for(int j=0;j<Y;j++){
        //     while(a[i][j]<0||a[i][j]%2){
        //         tev.push_back({i,j+1,3});
        //         a[i][j]++;
        //         a[i][j+1]-=3;
        //     }
        }
        if(a[i][Y]<0||a[i][Y]%2){
            cout<<"No\n";
            return;
        }
        for(int j=tev.size()-1;j>=0;j--)ev.push_back(tev[j]);
        for(int j=0;j<=Y;j++){
            while(a[i][j]){
                a[i-1][j]++;
                a[i][j]-=2;
                ev.push_back({i,j,2});
            }
        }
    }
    for(int j=Y;j>0;j--){
        if(a[0][j]%3){
            cout<<"No\n";
            return;
        }
        while(a[0][j]){
            a[0][j-1]++;
            a[0][j]-=3;
            ev.push_back({0,j,3});
        }
    }
    cout<<"Yes\n"<<ev.size()<<'\n';
    for(auto&[x,y,cnt]:ev){
        auto& V=pos[x][y];
        cout<<cnt<<' ';
        ll mn=V.back();
        for(int i=0;i<cnt;i++){
            mn=min(mn,V.back());
            cout<<V.back()<<' ';
            V.pop_back();
        }
        (cnt==2?pos[x-1][y]:pos[x][y-1]).push_back(mn);
        cout<<'\n';
    }
}
//=======================
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    signed T=1;
    cin>>T;
    while(T--)run();
}