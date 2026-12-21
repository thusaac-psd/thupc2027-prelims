#include<bits/stdc++.h>
#define int __int128
#define pii pair<int,int>
using namespace std;
const int mod=998244353;
inline int read()
{
    int x=0,f=1;char c=getchar();
    while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
    while(c>='0'&&c<='9'){x=(x<<3)+(x<<1)+(c^48),c=getchar();}
    return x*f;
}

pii w(pii x,pii y){return {y.first-x.first,y.second-x.second};}
bool check(pii p1,pii p2,pii p3,pii q1,pii q2,pii q3)
{
    int ux=2*p2.first-p1.first-p3.first,uy=2*p2.second-p1.second-p3.second;
    int vx=p2.first+p3.first-2*p1.first,vy=p2.second+p3.second-2*p1.second;

    int x1=q1.first-p1.first,x2=q1.second-p1.second;
    
    int pp=x1*vy-x2*vx,qq=x2*ux-x1*uy,pq=ux*vy-vx*uy;

    if(pp%pq==0&&qq%pq==0)return 1;
    return 0;
}

void solve()
{
    pii p1,p2,p3,q1,q2,q3;
    p1.first=read(),p1.second=read();
    p2.first=read(),p2.second=read();
    p3.first=read(),p3.second=read();
    q1.first=read(),q1.second=read();
    q2.first=read(),q2.second=read();
    q3.first=read(),q3.second=read();

    vector<pii>v1,v2;
    v1.push_back(w(p1,p2)),v1.push_back(w(p2,p3)),v1.push_back(w(p3,p1));
    v2.push_back(w(q1,q2)),v2.push_back(w(q2,q3)),v2.push_back(w(q3,q1));
    sort(v1.begin(),v1.end()),sort(v2.begin(),v2.end());
    for(int i=0;i<3;i++)
    {
        if(v1[i]!=v2[i])
        {
            cout<<"No"<<endl;
            return;
        }
    }

    if(check(p1,p2,p3,q1,q2,q3)||check(p2,p3,p1,q2,q3,q1)||check(p3,p1,p2,q3,q1,q2))cout<<"Yes"<<endl;
    else cout<<"No"<<endl;
}

signed main()
{
    int T=read();
    while(T--)solve();
    return 0;
}