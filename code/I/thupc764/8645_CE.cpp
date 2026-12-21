#include <bits/stdc++.h>
#define int __int128
#define double long double
#define pii pair<int,int>
#define sqrt sqrtl
using namespace std;
constexpr int N=200100,M=5010;
int read(){
    int r=0,f=1;
    char c=getchar();
    while(!isdigit(c)){
        if(c=='-')f=-1;
        c=getchar();
    }
    while(isdigit(c)){
        r=r*10+c-48;
        c=getchar();
    }
    return r*f;
}
struct node{
    int x,y;
    void input(){
        x=read();
        y=read();
    }
    node operator+(node b){
        return {x+b.x,y+b.y};
    }
    node operator-(node b){
        return {x-b.x,y-b.y};
    }
    bool operator!=(node b){
        return x!=b.x||y!=b.y;
    }
};
bool chk(node _a[],node _b[]){
    node a[4],b[4];
    for(int i=1;i<=3;i++)a[i]=_a[i],b[i]=_b[i];
    // for(int i=1;i<=3;i++)cerr << a[i].x << ' ' << a[i].y << ' ';
    // cerr << '\n';
    // for(int i=1;i<=3;i++)cerr << b[i].x << ' ' << b[i].y << ' ';
    // cerr << '\n';
    for(int i=1;i<=3;i++)b[i]=b[i]-a[1];
    for(int i=3;i;i--)a[i]=a[i]-a[1];
    // cerr << "----\n";
    // for(int i=1;i<=3;i++)cerr << a[i].x << ' ' << a[i].y << ' ';
    // cerr << '\n';
    // for(int i=1;i<=3;i++)cerr << b[i].x << ' ' << b[i].y << ' ';
    // cerr << '\n';
    // cerr << a[1].x << ',' << a[1].y << ' ' << b[1].x << ',' << b[1].y << '\n';
    node v1,v2;
    v1=a[2]+a[3]-a[1]-a[1];
    v2=a[2]+a[2]-a[3]-a[3];
    // cerr << v1.x << ',' << v1.y << '\n';
    // cerr << v2.x << ',' << v2.y << '\n'; 
    node to=a[1]-b[1];
    // cerr << to.x << ',' << to.y << '\n';
    int del=abs(v2.x*v1.y-v2.y*v1.x);
    if(abs(to.x*v1.y-v1.x*to.y)%del!=0 || abs(v2.x*to.y-to.x*v2.y)%del!=0){
        return 0;
    }
    for(int i=2;i<=3;i++)b[i]=b[i]-b[1];
    b[1]=a[1];
    for(int i=1;i<=6;i++){
        bool tag=1;
        for(int j=1;j<=3;j++)if(a[j]!=b[j])tag=0;
        if(tag){
            return 1;
        }
        if(i&1)b[2]=b[1]+b[3]-b[2];
        else b[3]=b[1]+b[2]-b[3];
    }
    return 0;
}
bool check(node _a[],node _b[]){
    node a[4],b[4];
    for(int i=1;i<=3;i++)a[i]=_a[i],b[i]=_b[i];
    for(int i=1;i<=6;i++){
        if(chk(a,b)){
            return 1;
        }
        if(i&1)a[2]=a[1]+a[3]-a[2];
        else a[3]=a[1]+a[2]-a[3];
    }
    return 0;
}
void solve(){
    node a[4],b[4];
    for(int i=1;i<=3;i++)a[i].input();
    for(int i=1;i<=3;i++)b[i].input();
    bool t=0;
    t|=check(a,b);
    swap(a[1],a[2]);
    swap(b[1],b[2]);
    t|=check(a,b);
    swap(a[2],a[3]);
    swap(b[2],b[3]);
    t|=check(a,b);
    swap(a[1],a[3]);
    swap(b[1],b[3]);
    t|=check(a,b);
    swap(a[1],a[2]);
    swap(b[1],b[2]);
    t|=check(a,b);
    swap(a[2],a[3]);
    swap(b[2],b[3]);
    t|=check(a,b);
    if(t)cout<<"Yes\n";
    else cout << "No\n";

    // for(int i=1;i<=6;i++){
    //     if(chk(a,b)){
    //         cout << "Yes\n";
    //         return;
    //     }
    //     if(i&1)a[2]=a[1]+a[3]-a[2];
    //     else a[3]=a[1]+a[2]-a[3];
    // }
    // cout << "No\n";
}
signed main(){
    // ios::sync_with_stdio(0);
    // cin.tie(0),cout.tie(0);
    int T=1;
    T=read();
    while(T--)solve();
    return 0;
}