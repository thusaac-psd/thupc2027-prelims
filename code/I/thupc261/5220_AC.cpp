#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
struct pii{
    ll x,y;
    pii operator-(const pii &b)const{return {x-b.x,y-b.y};}
};
ll cross(pii a,pii b){return a.x*b.y-a.y*b.x;}
pii p[5],q[5],a,b,ss[9],qq[5];
bool check(pii c){
    return cross(b,c)%cross(a,b)==0 && cross(a,c)%cross(a,b)==0;
}
pii calc(pii c){
    return (pii){cross(c,b)/cross(a,b),cross(a,c)/cross(a,b)};
}
bool solve(){
    for(int i=1;i<=3;i++) cin>>p[i].x>>p[i].y;
    for(int i=1;i<=3;i++) cin>>q[i].x>>q[i].y;
    a=p[2]-p[1],b=p[3]-p[1];
    ss[1]=(pii){1,0};
    ss[2]=(pii){-1,0};
    ss[3]=(pii){0,1};
    ss[4]=(pii){0,-1};
    ss[5]=(pii){1,-1};
    ss[6]=(pii){-1,1};
    for(int i=1;i<=3;i++){
        q[i]=q[i]-p[1];
        if(!check(q[i])) return false;
        else q[i]=calc(q[i]);
        if(((q[i].x-q[i].y)%3+3)%3!=i-1) return false;
    }
    qq[1]=q[1]-q[2],qq[2]=q[1]-q[3],qq[3]=q[2]-q[3];
    for(int i=1;i<=3;i++){
        bool flag=false;
        for(int j=1;j<=6;j++)
            if(qq[i].x==ss[j].x && qq[i].y==ss[j].y) flag=true;
        if(!flag) return false;
    }
    return true;

}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);

    int T; cin>>T;
    while(T--){
        if(solve()) puts("Yes");
        else puts("No");
    }
    return 0;
}