#include <bits/stdc++.h>

using namespace std;

#define int long long 
#define po pair<int,int>
#define x first
#define y second
int t;

int cross(po a,po b){
    return a.x*b.y-a.y*b.x;
}

signed main(){
    cin>>t;
    while(t--){
        po a,b,c,d,e,f;
        cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y>>d.x>>d.y>>e.x>>e.y>>f.x>>f.y;
        po u1={a.x-c.x,a.y-c.y},u2={b.x-c.x,b.y-c.y};
        po v1={d.x-f.x,d.y-f.y},v2={e.x-f.x,e.y-f.y};
        po r={f.x-c.x,f.y-c.y};
        int m=cross(u1,u2);
        if(m==0){
            cout<<"No\n";
            continue;
        }
        int X=cross(r,u2),Y=cross(u1,r);
        if(X%m!=0 || Y%m!=0){
            cout<<"No\n";
            continue;
        }
        X/=m,Y/=m;
        if((X%3+3)%3!=(Y%3+3)%3){
            cout<<"No\n";
            continue;
        }
        po x={u2.x-u1.x,u2.y-u1.y},y={u1.x-u2.x,u1.y-u2.y};
        po nx={-u1.x,-u1.y},ny={-u2.x,-u2.y};
        if((v1==u1 && v2==u2) || (v1==u1 && v2==y) || (v1==x && v2==u2) || (v1==x && v2==nx) || (v1==ny && v2==y) || (v1==ny && v2==nx))
            cout<<"Yes\n";
        else
            cout<<"No\n";
    }
    return 0;
}