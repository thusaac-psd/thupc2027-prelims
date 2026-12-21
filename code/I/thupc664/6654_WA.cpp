#include<bits/stdc++.h>
#define int __int128
using namespace std;
bool solve1(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3){//判全等
    if (u1-x1!=u2-x2||u2-x2!=u3-x3||v1-y1!=v2-y2||v2-y2!=v3-y3) return 0;
    return 1;
}
int a,b,c,d;
bool solve2(int x1,int y1,int u1,int v1){
    int dt1=x1-u1,dt2=y1-v1;//cout<<dt1<<' '<<dt2<<' ';
    if (b*c==a*d) return (b*dt1-a*dt2==0&&d*dt1-c*dt2==0);
    else return ((b*dt1-a*dt2)%(b*c-a*d)==0&&(d*dt1-c*dt2)%(a*d-b*c)==0);
}
signed main(){
    signed T;
    cin>>T;
    while (T--){
        signed x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3>>u1>>v1>>u2>>v2>>u3>>v3;
        bool ans=0;
        ans|=solve1(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u1,v1,u3,v3,u2,v2);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u2,v2,u1,v1,u3,v3);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u2,v2,u3,v3,u1,v1);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u3,v3,u1,v1,u2,v2);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u3,v3,u2,v2,u1,v1);
        x1=x2+x3-x1,y1=y2+y3-y1;
        ans|=solve1(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u1,v1,u3,v3,u2,v2);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u2,v2,u1,v1,u3,v3);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u2,v2,u3,v3,u1,v1);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u3,v3,u1,v1,u2,v2);
        ans|=solve1(x1,y1,x2,y2,x3,y3,u3,v3,u2,v2,u1,v1);
        a=3*(x1-x2),b=3*(y1-y2),c=x2+x3-2*x1,d=y2+y3-2*y1;
        ans&=solve2(x1,y1,u1,v1);
        ans&=solve2(x2,y2,u2,v2);
        ans&=solve2(x3,y3,u3,v3);
        if (ans) cout<<"Yes\n";
        else cout<<"No\n";
    }
}
