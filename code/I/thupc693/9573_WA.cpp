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
        cd[0][1]=(x2-x1)*(x2-x1)+(y2-yo)*(y2-yo);
        cd[0][2]=(x3-x2)*(x3-x2)+(y3-y2)*(y3-y2);
        cd[0][3]=(x3-x1)*(x3-x1)+(y3-yo)*(y3-yo);
        cd[1][1]=(dx2-dx1)*(dx2-dx1)+(dy2-dy1)*(dy2-dy1);
        cd[1][2]=(dx3-dx2)*(dx3-dx2)+(dy3-dy2)*(dy3-dy2);
        cd[1][3]=(dx3-dx1)*(dx3-dx1)+(dy3-dy1)*(dy3-dy1);
        sort(cd[0]+1,cd[0]+4);
        sort(cd[1]+1,cd[1]+4);
        if(cd[0][1]!=cd[1][1]||
        cd[0][2]!=cd[1][2]||
        cd[0][3]!=cd[1][3])
        {
            printf("NO\n");
            continue;
        }
        ll fx1,fx2,fx3,fy1,fy2,fy3;
        fx1=(x2-x1),fy1=(y2-yo);
        fx2=(x2-x3),fy2=(y2-y3);
        fx3=(x3-x1),fy3=(y3-yo);
        ll cx=dx1-x1,cy=dy1-yo;

        ll za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        ll zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);

        // cout<<fx2<<' '<<fy2<<endl;
        // cout<<za<<' '<<zb<<endl;
        if(za*(fx1*fy2-fx2*fy1)!=(cx*fy2-cy*fx2)){
                printf("no\n");
                continue;

        }
        if(zb*(fx2*fy1-fx1*fy2)!=(cx*fy1-cy*fx1)){
            
                printf("no\n");
                continue;
        }
        if((za<0)==(zb<0)){
            if((za+zb)%3){
                printf("no\n");
                continue;
            }
        }
        else{
            if(max(abs(za),abs(zb))%3){
                printf("no\n");
                continue;
            }
        }

        cx=dx2-x2,cy=dy2-y2;
        za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);
        if(za*(fx1*fy2-fx2*fy1)!=(cx*fy2-cy*fx2)){
                printf("no\n");
                continue;

        }
        if(zb*(fx2*fy1-fx1*fy2)!=(cx*fy1-cy*fx1)){
            
                printf("no\n");
                continue;
        }
        if((za<0)==(zb<0)){
            if((za+zb)&1){
                printf("no\n");
                continue;
            }
        }
        else{
            if(max(abs(za),abs(zb))%3){
                printf("no\n");
                continue;
            }
        }

        cx=dx3-x3,cy=dy3-y3;
        za=(cx*fy2-cy*fx2)/(fx1*fy2-fx2*fy1);
        zb=(cx*fy1-cy*fx1)/(fx2*fy1-fx1*fy2);
        if(za*(fx1*fy2-fx2*fy1)!=(cx*fy2-cy*fx2)){
                printf("no\n");
                continue;

        }
        if(zb*(fx2*fy1-fx1*fy2)!=(cx*fy1-cy*fx1)){
            
                printf("no\n");
                continue;
        }
        if((za<0)==(zb<0)){
            if((za+zb)%3){
                printf("no\n");
                continue;
            }
        }
        else{
            if(max(abs(za),abs(zb))%3){
                printf("no\n");
                continue;
            }
        }
        // dg=(dx1-x1)/fx3
        printf("yes\n");
    }
    return 0;
}