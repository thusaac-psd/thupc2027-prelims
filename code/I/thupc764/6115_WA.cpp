#include <bits/stdc++.h>
#define int long long
#define double long double
#define pii pair<int,int>
#define sqrt sqrtl
using namespace std;
constexpr int N=200100,M=5010;
struct node{
    int x,y;
    void input(){
        cin >> x >> y;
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
void solve(){
    node a[4],b[4];
    for(int i=1;i<=3;i++)a[i].input();
    for(int i=1;i<=3;i++)b[i].input(),b[i]=b[i]-a[1];
    for(int i=3;i;i--)a[i]=a[i]-a[1];
    node v1,v2;
    v1=a[2]+a[3]-a[1];
    v2=a[2]+a[2]-a[3]-a[3];
    node to=a[1]-b[1];
    int del=v2.x*v1.y-v2.y*v1.x;
    if((to.x*v1.y-v1.x*to.y)%del!=0 || (v2.x*to.y-to.x*v2.y)%del!=0){
        cout << "No\n";
        return;
    }
    for(int i=2;i<=3;i++)b[i]=b[i]-b[1];
    b[1]=a[1];
    for(int i=1;i<=6;i++){
        bool tag=1;
        for(int j=1;j<=3;j++)if(a[j]!=b[j])tag=0;
        if(tag){
            cout << "Yes\n";
            return;
        }
        if(i&1)b[2]=b[3]-b[2];
        else b[3]=b[2]-b[3];
    }
    cout << "No\n";
}
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T=1;
    cin >> T;
    while(T--)solve();
    return 0;
}