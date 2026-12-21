#include<bits/stdc++.h>
#define int long long
using namespace std;
struct Node{
    int x,y;
};
struct Node__{
    int a[2][2];
};
signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;cin>>T;
    const Node__ mats[6]={
        {{{1,0},{0,1}}},
        {{{-1,1},{0,1}}},
        {{{1,0},{1,-1}}},
        {{{0,-1},{1,-1}}},
        {{{-1,1},{-1,0}}},
        {{{0,-1},{-1,0}}}
    };
    while(T--){
        int x1,y1,x2,y2,x3,y3;
        int u1,v1,u2,v2,u3,v3;
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        Node u{x2-x1,y2-y1},v{x3-x1,y3-y1};
        Node tu{u2-u1,v2-v1},tv{u3-u1,v3-v1};
        bool fl=0;
        for(int i=0;i<6;i++){
            int nx=mats[i].a[0][0]*u.x+mats[i].a[0][1]*v.x;
            int ny=mats[i].a[0][0]*u.y+mats[i].a[0][1]*v.y;
            int mx=mats[i].a[1][0]*u.x+mats[i].a[1][1]*v.x;
            int my=mats[i].a[1][0]*u.y+mats[i].a[1][1]*v.y;
            if(nx==tu.x&&ny==tu.y&&mx==tv.x&&my==tv.y){
                fl=1;
                break;
            }
        }
        if(!fl){
            cout<<"No\n";
            continue;
        }
        int dx=(int)u1-x1,dy=(int)v1-y1;
        int d=(int)u.x*v.y-(int)u.y*v.x;
        int an=dx*v.y-dy*v.x;
        int bn=u.x*dy-u.y*dx;
        if(an%d!=0||bn%d!=0){
            cout<<"No\n";
            continue;
        }
        int a=an/d,b=bn/d;
        if((a-b)%3!=0){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
    }
    return 0;
}
