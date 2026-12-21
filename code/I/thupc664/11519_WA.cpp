#include<bits/stdc++.h>
#define int __int128
#define ll long long
#define cen cout << endl
#define c1 cout << 1 << " "
#define cs cout << " "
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
bool check(int x1,int y1,int x2,int y2,int x3,int y3,int u1,int v1,int u2,int v2,int u3,int v3) {
    if (!solve1(x1,y1,x2,y2,x3,y3,u1,v1,u2,v2,u3,v3))return 0;
    return solve2(x1,y1,u1,v1)&&solve2(x2,y2,u2,v2)&&solve2(x3,y3,u3,v3);
}
void f() {
    ll x[9],y[9],u[9],v[9];
    for (int i=1;i<=3;i++)cin >> x[i] >> y[i];
    for (int i=1;i<=3;i++)cin >> u[i] >> v[i];
    bool ans=0;
    for (int i=0;i<4;i++) {
        int p[3]={1,2,3};
        int x1=x[1],x2=x[2],x3=x[3],y1=y[1],y2=y[2],y3=y[3];
        if (i==1)x1=x2+x3-x1,y1=y2+y3-y1;
        if (i==2)x2=x1+x3-x2,y2=y1+y3-y2;
        if (i==3)x3=x1+x2-x3,y3=y1+y2-y3;
        a=3*(x1-x2),b=3*(y1-y2),c=x2+x3-2*x1,d=y2+y3-2*y1;
        // do {
        //     ans|=check(x1,y1,x2,y2,x3,y3,u[p[0]],v[p[0]],u[p[1]],v[p[1]],u[p[2]],v[p[2]]);
        // }while (next_permutation(p,p+3));
        do {
            if ((p[0]==1&&p[1]==2&&p[2]==3)||(p[0]==2&&p[1]==3&&p[2]==1)||(p[0]==3&&p[1]==1&&p[2]==2)){
                ans|=check(x1,y1,x2,y2,x3,y3,u[p[0]],v[p[0]],u[p[1]],v[p[1]],u[p[2]],v[p[2]]);
            }
        }while (next_permutation(p,p+3));
    }
    cout << (ans?"Yes":"No");
}
signed main() {
    ll t;cin >> t;
    while (t--) {
        f();
        cen;
    }
}
