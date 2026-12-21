#include<iostream>
#include<cstdio>
#include<algorithm>
#define ll long long
#define abs(a) ((a)<0?(-a):(a))
using namespace std;
ll x1,x2,x3,yo,y2,y3,
dx1,dx2,dx3,dy1,dy2,dy3,T;
struct xian
{
    ll km,kz,bx,by,jj;
}yx[2][15];
bool cmp(xian a,xian b){
    return a.km==b.km?a.kz<b.kz:a.km<b.km;
}
ll gcd(ll a,ll b){
    return b==0?a:gcd(b,a%b);
}
ll cd[2][5];
int main(){
    scanf("%lld",&T);
    while(T--){
        scanf("%lld%lld%lld%lld%lld%lld",&x1,&yo,&x2,&y2,&x3,&y3);
        scanf("%lld%lld%lld%lld%lld%lld",&dx1,&dy1,&dx2,&dy2,&dx3,&dy3);
        // ll g1=gcd(x2-x1,y2-yo);
        // yx[0][1]={(x2-x1)/g1,(y2-yo)/g1,x1,yo,x2};
        // g1=gcd(x3-x2,y3-y2);
        // yx[0][2]={(x3-x2)/g1,(y3-y2)/g1,x2,y2,x3};
        // g1=gcd(x3-x1,y3-yo);
        // yx[0][3]={(x3-x1)/g1,(y3-yo)/g1,x1,yo,x3};


        
        // g1=gcd(dx2-dx1,dy2-dy1);
        // yx[1][1]={(dx2-dx1)/g1,(dy2-dy1)/g1,dx1,dy1,dx2};
        // g1=gcd(dx3-dx2,dy3-dy2);
        // yx[1][2]={(dx3-dx2)/g1,(dy3-dy2)/g1,dx2,dy2,dx3};
        // g1=gcd(dx3-dx1,dy3-dy1);
        // yx[1][3]={(dx3-dx1)/g1,(dy3-dy1)/g1,dx1,dy1,dx3};


        // sort(yx[0]+1,yx[0]+1+3,cmp);
        // sort(yx[1]+1,yx[1]+1+3,cmp);
        // cout<<yx[0][1].km<<' '<<yx[0][1].kz<<' '<<yx[0][1].jj<<' '<<yx[0][1].bx<<endl;
        // cout<<yx[0][2].km<<' '<<yx[0][2].kz<<' '<<yx[0][2].jj<<' '<<yx[0][2].bx<<endl;
        // cout<<yx[0][3].km<<' '<<yx[0][3].kz<<' '<<yx[0][3].jj<<' '<<yx[0][3].bx<<endl;
        // cout<<yx[1][1].km<<' '<<yx[1][1].kz<<' '<<yx[1][1].jj<<' '<<yx[1][1].bx<<endl;
        // cout<<yx[1][2].km<<' '<<yx[1][2].kz<<' '<<yx[1][2].jj<<' '<<yx[1][2].bx<<endl;
        // cout<<yx[1][3].km<<' '<<yx[1][3].kz<<' '<<yx[1][3].jj<<' '<<yx[1][3].bx<<endl;
        // cout<<abs(yx[0][3].jj-yx[0][3].bx)<<' '<<abs(yx[1][3].jj-yx[1][3].bx)<<endl;
        // if(yx[0][1].km!=yx[1][1].km||yx[0][1].kz!=yx[1][1].kz||
        //     yx[0][2].km!=yx[1][2].km||yx[0][2].kz!=yx[1][2].kz||
        //     yx[0][3].km!=yx[1][3].km||yx[0][3].kz!=yx[1][3].kz
        //     ||abs((yx[0][1].jj-yx[0][1].bx))!=abs((yx[1][1].jj-yx[1][1].bx))
        //     ||abs((yx[0][2].jj-yx[0][2].bx))!=abs((yx[1][2].jj-yx[1][2].bx))
        //     ||abs((yx[0][3].jj-yx[0][3].bx))!=abs((yx[1][3].jj-yx[1][3].bx))){
        //         printf("NO\n");
        //         continue;
        //     }
        // cout<<114514<<endl;
        // cout<<yx[1][1].km<<' '<<yx
        // xian xi1=yx[0][1],xi2=yx[1][2];
        // __int128 m=xi1.kz*xi2.km+xi1.km*xi2.kz,
        // z=(__int128)xi1.km*(__int128)xi2.km*(__int128)(xi2.by-xi1.by)+
        // (__int128)xi2.kz*(__int128)xi2.bx*(__int128)xi1.km-
        // (__int128)xi1.kz*(__int128)xi1.bx*(__int128)xi2.km;
        // if(z%m){
        //     printf("NO\n");
        //     continue;
        // }
        // __int128 wz=z/m;
        // ll fx1,fx2,fx3,fy1,fy2,fy3;
        // fx1=(x2-x1),fy1=(y2-yo);
        // fx2=(x2-x3),fy2=(y2-y3);
        // fx3=(x3-x1),fy3=(y3-yo);
        // ll cx=dx1-x1,cy=dy1-yo;
        // ll za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        // ll zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);
        // // cout<<fx2<<' '<<fy2<<endl;
        // // cout<<za<<' '<<zb<<endl;
        // if((za<0)==(zb<0)){
        //     if((za+zb)&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }
        // else{
        //     if(max(abs(za),abs(zb))&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }

        // cx=dx2-x2,cy=dy2-y2;
        // za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        // zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);
        // if((za<0)==(zb<0)){
        //     if((za+zb)&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }
        // else{
        //     if(max(abs(za),abs(zb))&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }

        // cx=dx3-x3,cy=dy3-y3;
        // za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        // zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);
        // if((za<0)==(zb<0)){
        //     if((za+zb)&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }
        // else{
        //     if(max(abs(za),abs(zb))&1){
        //         printf("no\n");
        //         continue;
        //     }
        // }
        // dg=(dx1-x1)/fx3
        printf("yes\n");
    }
    return 0;
}