#include<bits/stdc++.h>
#define int long long 
using namespace std;
struct nd{
    int x,y;
    void it(){
        cin>>x>>y;
    }
    nd operator + (nd a){
        return nd{x+a.x,y+a.y};
    }
    nd operator - (){
        return nd{-x,-y};
    }
    nd operator - (nd a){
        return nd{x-a.x,y-a.y};
    }
    nd operator * (int a){
        return nd{x*a,y*a};
    }
    bool operator == (nd a){
        return x==a.x && y==a.y;
    }
    bool operator != (nd a){
        return !(x==a.x && y==a.y);
    }
};
int cs(nd x,nd y){
    return x.x*y.y-x.y*y.x;
}
int dis(nd x,nd y){
    return (x.x-y.x)*(x.x-y.x)+(x.y-y.y)*(x.y-y.y);
}
void sl(){
    nd p[3],q[3];
    for (int i=0;i<3;i++) p[i].it();
    for (int i=0;i<3;i++) q[i].it();
    int c=cs(p[1]-p[0],p[2]-p[0]),M[3][3];
    if (!c){
        cout<<"No\n";
        return ;
    }
    for (int i=0;i<3;i++){ 
        nd d=q[i]-p[0];
        int ac=cs(d,p[2]-p[0]),bc=cs(p[1]-p[0],d);
        if (ac%c || bc%c){
            cout<<"No\n";
            return ;
        }
        M[i][1]=ac/c;
        M[i][2]=bc/c;
        M[i][0]=1-M[i][1]-M[i][2];
    }
    // cout<<111<<endl;
    for (int i=0;i<3;i++){
        int tp[3];
        for (int j=0;j<3;j++) tp[j]=(M[i][j]-(i==j))%3+3;
        if (tp[1]%3!=tp[0]%3 || tp[2]%3!=tp[0]%3){
            cout<<"No\n";
            return ;
        }
    }
    int dp[3]={dis(p[0],p[1]),dis(p[1],p[2]),dis(p[0],p[2])};
    int dq[3]={dis(q[0],q[1]),dis(q[1],q[2]),dis(q[0],q[2])};
    sort(dp,dp+3);
    sort(dq,dq+3);
    for (int i=0;i<3;i++){
        if (dp[i]!=dq[i]){
            cout<<"No\n";
            return ;
        }
    }
    cout<<"Yes\n";
}
signed main(){
    int _=1;
    cin>>_;
    while (_--){
        sl();
    }
}