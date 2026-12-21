#include<bits/stdc++.h>
using namespace std;
long long x[10],y[10],u[10],v[10];
int dis1(int p,int q)
{
    return (x[p]-x[q])*(x[p]-x[q])+(y[p]-y[q])*(y[p]-y[q]);
}
int dis2(int p,int q)
{
    return (u[p]-u[q])*(u[p]-u[q])+(v[p]-v[q])*(v[p]-v[q]);
}
int main()
{
    int t;
    cin>>t;
    while(t--)
    {
        for(int i=1;i<=3;i++)
        {
            cin>>x[i]>>y[i];
        }
        for(int i=1;i<=3;i++)
        {
            cin>>u[i]>>v[i];
        }
        long long c[10];
        long long a1=y[1]-y[2],b1=x[2]-x[1];
        long long c0=a1*x[1]+b1*y[1];
        long long dc0=a1*x[3]+b1*y[3]-c0;
        long long a2=y[2]+y[3]-2*y[1];
        long long b2=2*x[1]-x[2]-x[3];
        c[1]=x[1]*a2+y[1]*b2;
        c[2]=x[2]*a2+y[2]*b2;
        c[3]=x[3]*a2+y[3]*b2;
        long long dc1=a2*(3*x[3]-3*x[1])+b2*(3*y[3]-3*y[1]);
        bool flag=1;
        for(int i=1;i<=3;i++)
        {
            long long tmp=a1*u[i]+b1*v[i];
            if((tmp-c0)%dc0!=0)
            {
                flag=0;
                break;
            }
            if((a2*u[i]+b2*v[i]-c[i])%dc1!=0)
            {
                flag=0;
                break;
            }
        }
        int f[10],g[10];
        f[1]=dis1(1,2);
        f[2]=dis1(2,3);
        f[3]=dis1(3,1);
        g[1]=dis2(1,2);
        g[2]=dis2(2,3);
        g[3]=dis2(3,1);
        sort(f+1,f+4);
        sort(g+1,g+4);
        for(int i=1;i<=3;i++)
        {
            if(f[i]!=g[i])flag=0;
        }
        if(flag)cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
    }
}
