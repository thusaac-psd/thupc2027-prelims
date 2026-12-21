#include <bits/stdc++.h>
typedef long long ll; typedef __int128 lll;
struct P{ll x,y;};
static inline P operator-(P a,P b){return (P){a.x-b.x,a.y-b.y};}
static inline lll det(P a,P b){return (lll)a.x*b.y-(lll)a.y*b.x;}
static const int G[6][4]={{1,0,0,1},{-1,1,-1,0},{1,0,1,-1},{0,-1,-1,0},{-1,1,0,1},{0,-1,1,-1}};
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    static char out[1<<20]; int o=0;
    while(T--){
        P p[3],q[3];
        scanf("%lld %lld %lld %lld %lld %lld",&p[0].x,&p[0].y,&p[1].x,&p[1].y,&p[2].x,&p[2].y);
        scanf("%lld %lld %lld %lld %lld %lld",&q[0].x,&q[0].y,&q[1].x,&q[1].y,&q[2].x,&q[2].y);
        P u1=p[1]-p[0],v1=p[2]-p[0],u2=q[1]-q[0],v2=q[2]-q[0];
        bool yes=false;
        if(det(u1,v1)!=0&&det(u2,v2)!=0){
            bool same=false;
            for(int m=0;m<6&&!same;m++){
                ll a=G[m][0],b=G[m][1],c=G[m][2],d=G[m][3];
                P ru={(ll)(a*u1.x+b*v1.x),(ll)(a*u1.y+b*v1.y)};
                P rv={(ll)(c*u1.x+d*v1.x),(ll)(c*u1.y+d*v1.y)};
                if(ru.x==u2.x&&ru.y==u2.y&&rv.x==v2.x&&rv.y==v2.y) same=true;
            }
            if(same){
                P c1={u1.x+v1.x,u1.y+v1.y},c2={2*v1.x-u1.x,2*v1.y-u1.y};
                lll dd=det(c1,c2);
                P w={q[0].x-p[0].x,q[0].y-p[0].y};
                if(det(w,c2)%dd==0&&det(c1,w)%dd==0) yes=true;
            }
        }
        if(yes){out[o++]='Y';out[o++]='e';out[o++]='s';}
        else{out[o++]='N';out[o++]='o';}
        out[o++]='\n';
    }
    fwrite(out,1,o,stdout); return 0;
}