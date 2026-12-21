#include<iostream>
#include<algorithm>
#include<vector>
#define int long long
using namespace std;
int t;
int x[5],y[5],u[5],v[5];
struct node{
    int dx,dy;
}a[5],b[5];
bool operator<(const node &x,const node &y){
    if(x.dx!=y.dy)return x.dx<y.dx;
    return x.dy<y.dy;
}
int cur;
int ab(int x){
    return (x>0?x:-x);
}
int xa,ya,xb,yb;
bool chk(int dx,int dy)
{
    // cout<<dx<<" "<<dy<<endl;
    int aa=ab(dy*xa-dx*ya);
    int bb=ab(xa*yb-xb*ya);
    if(aa%bb)return 0;
    aa=ab(dy*xb-dx*yb);
    if(aa%bb)return 0;
    return 1;
}
signed main()
{
    ios::sync_with_stdio(0);cin.tie(0),cout.tie(0);
    cin>>t;
    while(t--)
    {
        for(int i=1;i<=3;i++)cin>>x[i]>>y[i];
        for(int i=1;i<=3;i++)cin>>u[i]>>v[i];
        cur=0;
        for(int i=1;i<=3;i++)
            for(int j=i+1;j<=3;j++)
            {
                cur++;
                a[cur]={x[i]-x[j],y[i]-y[j]};
                b[cur]={u[i]-u[j],v[i]-v[j]};
                if(a[cur].dx<0||a[cur].dx==0&&a[cur].dy<0)a[cur].dx*=-1,a[cur].dy*=-1;
                if(b[cur].dx<0||b[cur].dx==0&&b[cur].dy<0)b[cur].dx*=-1,b[cur].dy*=-1;
            }
        sort(a+1,a+cur+1);sort(b+1,b+cur+1);
        bool flag=1;
        for(int i=1;i<=cur;i++)
            if(a[i].dx!=b[i].dx||a[i].dy!=b[i].dy)
            {
                flag=0;
                break;
            }
        if(!flag)
        {
            cout<<"No\n";
            continue;
        }
        xa=x[1]+x[2]-2*x[3];
        ya=y[1]+y[2]-2*y[3];
        xb=x[2]+x[3]-2*x[1];
        yb=y[2]+y[3]-2*y[1];
        // cout<<xa<<" "<<ya<<" "<<xb<<" "<<yb<<endl;
        for(int i=1;i<=3;i++)
            if(!chk(u[i]-x[i],v[i]-y[i]))flag=0;
        if(!flag)
        {
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
    }
    return 0;
}
/*
1
0 0 2 0 0 2
0 0 0 2 2 0
*/