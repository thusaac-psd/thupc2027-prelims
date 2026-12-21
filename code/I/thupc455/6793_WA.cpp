#include<bits/stdc++.h>
using namespace std;

#define int long long

#define pii pair<int,int>
#define fi first
#define se second

pii x[4],y[4],tmp[4];

pii delt(pii A,pii B)
{return {A.fi-B.fi,A.se-B.se};}

bool eql()
{return (delt(x[1],x[2])==delt(y[1],y[2]))
    and (delt(x[2],x[3])==delt(y[2],y[3]))
    and (delt(x[3],x[1])==delt(y[3],y[1]));}

void mov(pii &A,pii B,pii C)
{
    A.fi=B.fi+C.fi-A.fi;
    A.se=B.se+C.se-A.se;
}

bool ck()
{
    tmp[1]=tmp[2]=x[1];

    mov(tmp[1],x[2],x[3]);

    mov(x[2],x[1],x[3]);
    mov(tmp[2],x[2],x[3]);
    mov(x[2],x[1],x[3]);

    tmp[1]=delt(tmp[1],x[1]);
    tmp[2]=delt(tmp[2],x[1]);

    pii d=delt(y[1],x[1]);

    int a=tmp[1].fi,b=tmp[2].fi
        ,u=tmp[1].se,v=tmp[2].se,p=d.fi,q=d.se;
    
    if(!a)
        swap(a,u),swap(b,v),swap(p,q);
    
    int Y;
    if(b*u-a*v!=0 and abs(p*u-a*q)%abs(b*u-a*v)!=0)
        return 0;
    
    if(b*u-a*v!=0)
        Y=(p*u-a*q)/(b*u-a*v);
    else
        Y=0;

    return abs(p-b*Y)%abs(a)==0;
}

void sol()
{
    for(int i=1;i<=3;++i)
        cin>>x[i].fi>>x[i].se;
    for(int i=1;i<=3;++i)
        cin>>y[i].fi>>y[i].se;

    if(eql() and ck())
        return cout<<"Yes\n",void();
    
    mov(x[1],x[2],x[3]);
    if(eql() and ck())
        return cout<<"Yes\n",void();
    mov(x[1],x[2],x[3]);
    

    mov(x[2],x[1],x[3]);
    if(eql() and ck())
        return cout<<"Yes\n",void();

    mov(x[3],x[1],x[2]);
    if(eql() and ck())
        return cout<<"Yes\n",void();
    mov(x[3],x[1],x[2]);

    mov(x[2],x[1],x[3]);


    mov(x[3],x[1],x[2]);
    if(eql() and ck())
        return cout<<"Yes\n",void();

    mov(x[2],x[1],x[3]);
    if(eql() and ck())
        return cout<<"Yes\n",void();
    mov(x[2],x[1],x[3]);

    mov(x[3],x[1],x[2]);

    cout<<"No\n";
}

signed main()
{
    // freopen("1.in","r",stdin);
    // freopen("1.out","w",stdout);

    int T;cin>>T;
    while(T--)
        sol();

    return 0;
}