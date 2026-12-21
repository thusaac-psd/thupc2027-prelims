#include<bits/stdc++.h>
using namespace std;
int Tc;
int X1,X2,X3,Y1,Y2,Y3;
int U1,U2,U3,V1,V2,V3;
int dx1,dx2,dy1,dy2;
typedef long long ll;
#define INF 0x3f3f3f3f3f3f3f3f
pair<ll,ll>solve(int X,int Y){
    ll q=1LL*dx2*dy1-1LL*dx1*dy2;
    ll p=1LL*X*dy1-1LL*dx1*Y;
    if(p%q!=0)return {INF,INF};
    ll k2=p/q;
    p=1LL*X*dy2-1LL*dx2*Y;
    q=1LL*dx1*dy2-1LL*dx2*dy1;
    if(p%q!=0)return {INF,INF};
    ll k1=p/q;
    return {k1,k2};
}
int main(){
    scanf("%d",&Tc);
    while(Tc--){
        scanf("%d%d%d%d%d%d",&X1,&Y1,&X2,&Y2,&X3,&Y3);
        scanf("%d%d%d%d%d%d",&U1,&V1,&U2,&V2,&U3,&V3);
        X2-=X1,X3-=X1,U1-=X1,U2-=X1,U3-=X1;
        Y2-=Y1,Y3-=Y1,V1-=Y1,V2-=Y1,V3-=Y1;
        dx1=X2,dx2=X3,dy1=Y2,dy2=Y3;
        auto [tx1,ty1]=solve(U1,V1);
        auto [tx2,ty2]=solve(U2,V2);
        auto [tx3,ty3]=solve(U3,V3);
        if(tx1==INF || tx2==INF || tx3==INF){
            printf("No\n");
            continue;
        }
        if(!(((tx1-ty1)%3+3)%3==0 && ((tx2-ty2)%3+3)%3==1 && ((tx3-ty3)%3+3)%3==2)){
            printf("No\n");
            continue;
        }
        // printf("(%d,%d) (%d,%d) (%d,%d)\n",tx1,ty1,tx2,ty2,tx3,ty3);
        int mnx=min({tx1,tx2,tx3}),mxx=max({tx1,tx2,tx3});
        int mny=min({ty1,ty2,ty3}),mxy=max({ty1,ty2,ty3});
        if(mxx-mnx!=1 || mxy-mny!=1){
            printf("No\n");
            continue;
        }
        int lx=4*mnx+2-tx1-tx2-tx3,ly=4*mny+2-ty1-ty2-ty3;
        // printf("%d %d\n",lx,ly);
        if(lx-mnx!=ly-mny){
            printf("No\n");
            continue;
        }
        printf("Yes\n");
    }
    return 0;
}