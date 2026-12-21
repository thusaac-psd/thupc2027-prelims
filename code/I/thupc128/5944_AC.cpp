#include<bits/stdc++.h>
#define int long long
#define mod 998244353
using namespace std;
struct point{
    int x,y;
};
point operator -(point A,point B){
    return (point){A.x-B.x,A.y-B.y};
}
bool operator ==(point A,point B){
    return A.x==B.x&&A.y==B.y;
}
int cross(point A,point B){
    return A.x*B.y-A.y*B.x;
}
point p[3],q[3];
bool vis[3];
void solve(){
    for(int i=0;i<3;i++) cin>>p[i].x>>p[i].y;
    for(int i=0;i<3;i++) cin>>q[i].x>>q[i].y;
    point b[3];
    b[0]=p[1]-p[2];
    b[1]=p[2]-p[0];
    b[2]=p[0]-p[1];
    
    point c[3];
    c[0]=q[1]-q[2];
    c[1]=q[2]-q[0];
    c[2]=q[0]-q[1];
    
    for(int i=0;i<3;i++) vis[i]=0;
    for(int i=0;i<3;i++){
        bool flag=0;
        for(int j=0;j<3;j++){
            if(!vis[j]&&b[j]==c[i]){
                vis[j]=1;
                flag=1;
            }
        }
        if(!flag){
            cout<<"NO\n";
            return ;
        }
    }
    point t=q[0]-p[0];
    point v1=b[0]-b[1];
    point v2=b[1]-b[2];
    
    int D=cross(v1,v2);
    int D1=cross(t,v2);
    int D2=cross(v1,t);
    
    if(D1%D!=0||D2%D!=0){
        cout<<"NO\n";
    }else cout<<"YES\n";
}

signed main(){
    ios::sync_with_stdio(0);
    cin.tie(0); cout.tie(0);
    int tt;cin>>tt;
    while(tt--) solve();
}
/*
1
0 0 2 0 0 2
2 2 4 2 2 4

7
0 0 1 0 0 1
0 0 1 0 0 1
0 0 1 0 0 1
1 1 1 0 0 1
0 0 1 0 0 1
1 0 2 0 1 1
0 0 2 0 0 2
2 2 2 0 0 2
0 0 2 0 0 2
1 1 3 1 1 3
0 0 2 0 0 2
2 2 4 2 2 4
0 0 2 0 0 2
0 0 0 2 2 0

*/