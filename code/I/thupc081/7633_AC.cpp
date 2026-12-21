#include<bits/stdc++.h>
#define ll long long
#define il inline
#define pii pair<int,int>
#define e_b emplace_back
#define p_b push_back
#define fir first
#define sec second
#define gc getchar
#define ios ios::sync_with_stdio(0),cin.tie(0)
using namespace std;
const int N=2e5+5,mod=1e9+7,inf=1e9;
struct node{
    ll vx1,vy1,vx2,vy2,dx,dy;
    bool operator==(node a){return vx1==a.vx1&&vy1==a.vy1&&vx2==a.vx2&&vy2==a.vy2;}
};
node q[10];
ll gx[10],gy[10];
ll px[3],py[3],qx[3],qy[3];
void solve(){
    for(int i=0;i<3;i++)cin>>px[i]>>py[i];
    for(int i=0;i<3;i++)cin>>qx[i]>>qy[i];
    ll dx1=qx[1]-qx[0],dy1=qy[1]-qy[0];
    ll dx2=qx[2]-qx[0],dy2=qy[2]-qy[0];
    int h=0,t=1;
    q[0]={px[1]-px[0],py[1]-py[0],px[2]-px[0],py[2]-py[0],0,0};
    while(h<t){
        node a=q[h++];
        for(int i=0;i<3;i++){
            node b=a;
            if(i==0){
                b.dx+=a.vx1+a.vx2;
                b.dy+=a.vy1+a.vy2;
                b.vx1=-a.vx2;b.vy1=-a.vy2;
                b.vx2=-a.vx1;b.vy2=-a.vy1;
            }else if(i==1)b.vx1=a.vx2-a.vx1,b.vy1=a.vy2-a.vy1;
            else b.vx2=a.vx1-a.vx2,b.vy2=a.vy1-a.vy2;
            bool f=0;
            for(int p=0;p<t;p++)if(q[p]==b){f=1;break;}
            if(!f)q[t++]=b;
        }
    }
    int m=-1;
    for(int i=0;i<t;i++)
        if(q[i].vx1==dx1&&q[i].vy1==dy1&&q[i].vx2==dx2&&q[i].vy2==dy2)
            {m=i;break;}
    if(m==-1){cout<<"No\n";return;}
    for(int i=0;i<t;i++)
        gx[i]=q[i].vx1+q[i].vx2,gy[i]=q[i].vy1+q[i].vy2;
    ll tx1=0,ty1=0,e2x=0,e2y=0;
    for(int i=0;i<t;i++){
        if(!tx1&&!ty1)tx1=gx[i],ty1=gy[i];
        else if(tx1*gy[i]-ty1*gx[i]!=0){e2x=gx[i],e2y=gy[i];break;}
    }
    ll wx=qx[0]-px[0]-q[m].dx;
    ll wy=qy[0]-py[0]-q[m].dy;
    if(!e2x&&!e2y){
        if(!tx1&&!ty1){cout<<(!wx&&!wy?"Yes\n":"No\n");return;}
        if(tx1*wy-ty1*wx){cout<<"No\n";return;}
        if(tx1!=0)cout<<(wx%!tx1?"Yes\n":"No\n");
        else cout<<(wy%!ty1?"Yes\n":"No\n");
        return;
    }
    ll dt=tx1*e2y-ty1*e2x;
    ll na=wx*e2y-wy*e2x,nb=tx1*wy-ty1*wx;
    cout<<(na%dt==0&&nb%dt==0?"Yes\n":"No\n");
}
signed main(){
    ios;int T;cin>>T;
    while(T--)solve();
}