#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Point{
    ll x,y;
};
struct Tri{
    Point p[3];
    void M(int i){
        int j=(i+1)%3,k=(i+2)%3;
        p[i].x=p[j].x+p[k].x-p[i].x;
        p[i].y=p[j].y+p[k].y-p[i].y;
    }
}A,B,C;
bool check(){
   // cerr<<" ?? "<<B.p[0].x<<" "<<B.p[0].y<<" "<<B.p[1].x<<" "<<B.p[1].y<<" "<<B.p[2].x<<" "<<B.p[2].y<<endl;
    if(A.p[1].x-A.p[0].x!=B.p[1].x-B.p[0].x)return false;
    if(A.p[1].y-A.p[0].y!=B.p[1].y-B.p[0].y)return false;
    if(A.p[2].x-A.p[0].x!=B.p[2].x-B.p[0].x)return false;
    if(A.p[2].y-A.p[0].y!=B.p[2].y-B.p[0].y)return false;
   // cerr<<" ok! "<<endl;
    ll a=A.p[1].x+A.p[2].x-2*A.p[0].x;
    ll c=A.p[1].y+A.p[2].y-2*A.p[0].y;
    ll b=C.p[1].x+C.p[2].x-2*C.p[0].x;
    ll d=C.p[1].y+C.p[2].y-2*C.p[0].y;
    ll p=B.p[0].x-A.p[0].x,q=B.p[0].y-A.p[0].y;
    ll D=a*d-b*c;
    // cerr<<" ???? "<<a<<" "<<c<<" "<<b<<" "<<d<<" "<<p<<" "<<q<<endl;
    // cerr<<" "<<C.p[0].x<<" "<<C.p[1].x<<" "<<C.p[2].x<<endl;
    assert(D!=0);
    return (d*p-b*q)%D==0&&(a*q-c*p)%D==0;
}
void Solve(){
    for(int i=0;i<3;++i){
        cin>>A.p[i].x>>A.p[i].y;
    }
    for(int i=0;i<3;++i){
        cin>>B.p[i].x>>B.p[i].y;
    }
    C=A;
    C.M(2);
    for(int i=0;i<6;++i){
        B.M(i&1);
        if(check()){
            cout<<"Yes\n";
            return;
        }
    }
    cout<<"No\n";
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin>>T;
    while(T--)Solve();
    return 0;
}