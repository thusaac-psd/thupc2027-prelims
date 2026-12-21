#include<bits/stdc++.h>
#define int long long
using namespace std;
typedef __int128 i128;
struct P{
    int x,y;
};
i128 det(P a,P b){
    return (i128)a.x*b.y-(i128)a.y*b.x;
}
int TT,i,j,k,ep;
P p[4],q[4],u,v,t,ti,t3;
int pm[6][4]={{0,1,2,3},{0,1,3,2},{0,2,1,3},{0,2,3,1},{0,3,1,2},{0,3,2,1}};
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin>>TT;
    while(TT--){
        for(i=1;i<=3;i++)cin>>p[i].x>>p[i].y;
        for(i=1;i<=3;i++)cin>>q[i].x>>q[i].y;
        u={2*p[1].x-p[2].x-p[3].x,2*p[1].y-p[2].y-p[3].y};
        v={2*p[2].x-p[1].x-p[3].x,2*p[2].y-p[1].y-p[3].y};
        i128 d=det(u,v);
        if(d<0)d=-d;
        bool ok=false;
        for(ep=1;ep>=-1&&!ok;ep-=2){
            for(k=0;k<6;k++){
                t={q[1].x-ep*p[pm[k][1]].x,q[1].y-ep*p[pm[k][1]].y};
                bool same=true;
                for(i=2;i<=3;i++){
                    ti={q[i].x-ep*p[pm[k][i]].x,q[i].y-ep*p[pm[k][i]].y};
                    if(ti.x!=t.x||ti.y!=t.y){same=false;break;}
                }
                if(!same)continue;
                t3={3*t.x,3*t.y};
                i128 a=det(t3,v);
                i128 b=det(u,t3);
                if(a%d==0&&b%d==0){ok=true;break;}
            }
        }
        cout<<(ok?"Yes":"No")<<'\n';
    }
    return 0;
}