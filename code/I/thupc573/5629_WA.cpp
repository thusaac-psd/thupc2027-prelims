#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int T;
struct node{
    ll x,y;
    friend node operator + (node p,node q){
        return (node){p.x+q.x,p.y+q.y};
    }
    friend node operator - (node p,node q){
        return (node){p.x-q.x,p.y-q.y};
    }
}a[3],b[3],c[3];
inline ll crsprd(node p,node q){
    return p.x*q.y-q.x*p.y;
}
int main(){
    scanf("%d",&T);
    while(T--){
        for(int i=0;i<3;i++)scanf("%lld%lld",&a[i].x,&a[i].y);
        for(int i=0;i<3;i++)scanf("%lld%lld",&b[i].x,&b[i].y);
        node O=a[0],e1=a[2]-a[0],e2=a[1]-a[0];
        bool fl=1;
        for(int i=0;i<3;i++){
            node dif=b[i]-O;
            ll D=crsprd(e1,e2);
            if(crsprd(dif,e2)%D||crsprd(e1,dif)%D){
                fl=0;
                break;
            }
            c[i]={crsprd(dif,e2)/D,crsprd(e1,dif)/D};
 //           printf("%lld %lld\n",c[i].x,c[i].y);
            if(((c[i].y-c[i].x)%3+3)%3!=i){
                fl=0;
 //               printf("%d %lld\n",i,c[i].y-c[i].x);
                break;
            }
        }
        if(!fl)puts("No");
        else {
            node d[3];
            for(int i=0;i<2;i++){
                d[i]=c[i]-c[(i+1)%3];
                if(abs(d[i].x)>1||abs(d[i].y)>1)fl=0;
            }
            puts(fl?"Yes":"No");
        }
    }
    return 0;
}
/*
7
2 00100 1
3 00100 1
4 00100 1
5 11100 1
6 00100 1
7 10201 1
8 00200 2
9 22200 2
10 00200 2
11 11311 3
12 00200 2
13 22422 4
14 00200 2
15 00022 0
*/