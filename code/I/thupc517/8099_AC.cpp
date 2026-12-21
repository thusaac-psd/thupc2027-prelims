#include<string>
#include<iostream>
#include<algorithm>
using namespace std;

const int N=1e5+5;

int T;

struct node{
    long long x,y;
}a[5],b[5];

node add(node a,node b){
    node ret;
    ret.x=a.x+b.x;
    ret.y=a.y+b.y;
    return ret;
}

node sub(node a,node b){
    node ret;
    ret.x=a.x-b.x;
    ret.y=a.y-b.y;
    return ret;
}

node neg(node a){
    node ret;
    ret.x=-a.x;
    ret.y=-a.y;
    return ret;
}

bool same(node a,node b){
    return a.x==b.x&&a.y==b.y;
}

long long path(node a,node b){
    return a.x*b.y-a.y*b.x;
}

bool check(){
    node aa=sub(a[2],a[1]),bb=sub(a[3],a[1]);
    long long d=path(aa,bb);
    node v=sub(b[1],a[1]);

    long long na=path(v,bb);
    long long nb=path(aa,v);
    if(na%d||nb%d) return 0;

    long long a1=na/d;
    long long b1=nb/d;
    if((a1-b1)%3) return 0;

    node e1=sub(b[2],b[1]),e2=sub(b[3],b[1]);
    node c1[6]={aa,sub(bb,aa),sub(bb,aa),neg(bb),neg(bb),aa};
    node c2[6]={bb,bb,neg(aa),neg(aa),sub(aa,bb),sub(aa,bb)};

    for(int i=0;i<6;i++){
        if(same(e1,c1[i])&&same(e2,c2[i])) return 1;
    }

    return 0;
}

void solve(){
    for(int i=1;i<=3;i++) cin>>a[i].x>>a[i].y;
    for(int i=1;i<=3;i++) cin>>b[i].x>>b[i].y;
    if(check()) cout<<"YES"<<endl;
    else cout<<"NO"<<endl;
}

int main(){
    cin>>T;
    while(T--) solve();

    return 0;
}



