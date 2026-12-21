#include <bits/stdc++.h>
using namespace std;
#define int long long
struct node{
    int x,y;
};
int dis(node a,node b){
    int dx=a.x-b.x;
    int dy=a.y-b.y;
    return dx*dx+dy*dy;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--){
        node a[3],b[3];
        for(int i=0;i<3;i++)cin>>a[i].x>>a[i].y;
        for(int i=0;i<3;i++)cin>>b[i].x>>b[i].y;
        int da[3]={dis(a[0],a[1]),dis(a[1],a[2]),dis(a[2],a[0])};
        int db[3]={dis(b[0],b[1]),dis(b[1],b[2]),dis(b[2],b[0])};
        sort(da,da+3);
        sort(db,db+3);
        for(int i=0;i<3;i++)if(da[i]!=db[i]){
            cout<<"No"<<endl;
            continue;
        }
        int s1=a[0].x+a[1].x+a[2].x;
        int s2=a[0].y+a[1].y+a[2].y;
        pair<int,int>ansa={{(a[0].x%2+2)%2,(a[0].y%2+2)%2},{(a[1].x%2+2)%2,(a[1].y%2+2)%2},{(a[2].x%2+2)%2,(a[2].y%2+2)%2},{(s1%2+2)%2,(s2%2+2)%2}};
        s1=b[0].x+b[1].x+b[2].x;
        s2=b[0].y+b[1].y+b[2].y;
        pair<int,int>ansb={{(b[0].x%2+2)%2,(b[0].y%2+2)%2},{(b[1].x%2+2)%2,(b[1].y%2+2)%2},{(b[2].x%2+2)%2,(b[2].y%2+2)%2},{(s1%2+2)%2,(s2%2+2)%2}};
        sort(ansa,ansa+4);
        sort(ansb,ansb+4);
        bool ans=true;
        for(int i=0;i<4;i++){
            if(ansa[i]!=ansb[i]){
                cout<<"No"<<endl;
                ans=false;
                break;
            }
        }
        if(ans)cout<<"Yes"<<endl;
    }
    return 0;
}
