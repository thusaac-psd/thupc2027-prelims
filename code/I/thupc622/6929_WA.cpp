#include <cstring>
#include <string>
#include <stdio.h>
#include <cmath>
#include <algorithm>
#include <iostream>
#include <stack>
#include <queue>
#include <limits.h>
#include <list>
#include <set>
#include <map>
#include <unordered_map>
#include <bitset>
#include <random>
#include <vector>
#include <cassert>
#define sc scanf 
#define pr printf 
#define v1 first 
#define v2 second 
#define ll long long 
#define IINF 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
#define lowbit(x) ((x)&(-(x)))
using namespace std;
pair<ll,ll> a[3],b[3];
struct node{
    __int128 a,b,c;
};
pair<bool,pair<__int128,__int128>> solve(node nd1,node nd2){
    __int128 res1=nd1.a*nd2.b-nd2.a*nd1.b;
    __int128 res2=nd2.c*nd1.b-nd1.c*nd2.b;
    if(res2%res1)return {0,{0,0}};
    __int128 xx=res2/res1;
    res1=nd1.b*nd2.a-nd1.a*nd2.b;
    res2=nd2.c*nd1.a-nd1.c*nd2.a;
    if(res2%res1)return {0,{0,0}};
    __int128 yy=res2/res1;
    return {1,{xx,yy}};
}
node calc(pair<ll,ll> c,pair<ll,ll> d){
    return {(d.v2-c.v2),(c.v1-d.v1),(__int128)(c.v2-d.v2)*c.v1+(__int128)(d.v1-c.v1)*c.v2};
}
node calc2(ll a,ll b,pair<int,int> x){
    return {a,b,-(__int128)a*x.v1-b*x.v2};
}
bool mod(__int128 x,__int128 y){
    if(!x)return 1;
    if(!y)return 0;
    return x%y==0;
}
__int128 del(__int128 x,__int128 y){
    if(!x)return 0;
    if(!y)return 0;
    return x/y;
}
bool check3(pair<__int128,__int128> x,pair<__int128,__int128> y){
    if(!mod(x.v1,y.v1)||!mod(x.v2,y.v2))return 0;
    if(!y.v1||!y.v2)return 1;
    return del(x.v1,y.v1)==del(x.v2,y.v2);
}
__int128 del2(pair<__int128,__int128> x,pair<__int128,__int128> y){
    if(!y.v1)return del(x.v2,y.v2);return del(x.v1,y.v1);
}
#define ccc1 {res.v2.v1-a[0].v1,res.v2.v2-a[0].v2},{a[0].v1-a[2].v1,a[0].v2-a[2].v2}
#define ccc2 {b[0].v1-res.v2.v1,b[0].v2-res.v2.v2},{a[0].v1-a[1].v1,a[0].v2-a[1].v2}
bool check(){
    node l1=calc(a[0],a[1]),l2=calc(a[0],a[2]);
    node l3=calc2(l1.a,l1.b,b[0]);
    auto res=solve(l2,l3);
    // cout << (int)res.v2.v1 <<" "<< (int)res.v2.v2<<": " << a[0].v1 << " "<< a[0].v2 << endl;
    if(res.v1){
        // cout << 1;
        if(!check3(ccc1))return 0;
        // cout << 2;
        if(!check3(ccc2))return 0;
        // cout << 3;
        // cout << (int)del2(ccc1)<<" "<<(int)del2(ccc2);
        if((del2(ccc1)+del2(ccc2))%2)return 0;
        bool ok=1;
        for(int i=1; i < 3; i++)ok&=(b[0].v1-a[0].v1)==(b[i].v1-a[i].v1);
        // cout << ok;
        for(int i=1; i < 3; i++)ok&=(b[0].v2-a[0].v2)==(b[i].v2-a[i].v2);
        // cout << ok;
        return ok;
    }
    else return 0;
}
void sl(int x,int y,int z){
    a[x]={a[y].v1+a[z].v1-a[x].v1,a[y].v2+a[z].v2-a[x].v2};
}
int main(){
    int t;sc("%d",&t);
    while(t--){
        for(int i=0; i < 3; i++)sc("%lld%lld",&a[i].v1,&a[i].v2);
        for(int i=0; i < 3; i++)sc("%lld%lld",&b[i].v1,&b[i].v2);
        // for(int i=0; i < 3; i++)cout << "{"<<a[i].v1 <<" "<< a[i].v2 << "}";cout << endl;
        if(check()){
            pr("Yes\n");continue;
        }
        sl(0,1,2);
        // for(int i=0; i < 3; i++)cout << "{"<<a[i].v1 <<" "<< a[i].v2 << "}";cout << endl;
        if(check()){
            pr("Yes\n");continue;
        }
        sl(2,0,1);
        if(check()){
            pr("Yes\n");continue;
        }
        sl(2,0,1);
        sl(1,0,2);
        if(check()){
            pr("Yes\n");continue;
        }
        sl(1,0,2);
        sl(0,1,2);
        sl(2,0,1);
        if(check()){
            pr("Yes\n");continue;
        }
        sl(2,0,1);
        sl(1,0,2);
        if(check()){
            pr("Yes\n");continue;
        }
        pr("No\n");
    }
    return 0;
}
/*
1
0 0 2 0 0 2
2 2 4 2 2 4

7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/