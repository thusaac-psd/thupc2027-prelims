#include<bits/stdc++.h>
using namespace std;
#define int long long
int read()
{
    int x=0,f=1;char ch=getchar();
    while(ch<'0'||ch>'9'){if(ch=='-')f=-1;ch=getchar();}
    while(ch>='0'&&ch<='9'){x=x*10+ch-'0';ch=getchar();}
    return x*f;
}
#define a2 array<int,2>
a2 a,b,c,A,B,C;
struct tri
{
    a2 a,b,c;
}S,T;
void init(a2 &a)
{
    a[0]=read(),a[1]=read();
}
a2 oper(a2 a,a2 b,a2 c)
{
    return {b[0]+c[0]-a[0],b[1]+c[1]-a[1]};
}
tri rev1(tri &x)
{
    return {oper(x.a,x.b,x.c),x.b,x.c};
}
tri rev2(tri &x)
{
    return {x.a,oper(x.b,x.a,x.c),x.c};
}
tri rev3(tri &x)
{
    return {x.a,x.b,oper(x.c,x.a,x.b)};
}
a2 dif(a2 &a,a2 &b){return {a[0]-b[0],a[1]-b[1]};}
bool sam(tri &x,tri &y)
{
    a2 aa=dif(x.a,y.a);
    return aa==dif(x.b,y.b)&&aa==dif(x.c,y.c);
}

int w[3][5];
bool check()
{
    // for(int i=1;i<=2;i++)
    // {
    //     for(int j=1;j<=4;j++) cout<<w[i][j]<<" ";
    //     cout<<endl;
    // }
    // cout<<endl;
	for(int i=1;i<=2;i++)
	{
		int pos=0;
		for(int j=1;j<=2;j++) if(w[j][i]) pos=j;
		if(!pos) continue;
		swap(w[i],w[pos]);
		for(int j=i+1;j<=2;j++)
		{
            if(w[j][i]%w[i][i]!=0) return false;
            int p=w[j][i]/w[i][i];
			for(int k=i;k<=4;k++) w[j][k]-=p*w[i][k];
		}
	}
    // for(int i=1;i<=2;i++)
    // {
    //     for(int j=1;j<=4;j++) cout<<w[i][j]<<" ";
    //     cout<<endl;
    // }
    for(int i=1;i<=2;i++)
    {
        bool fl=0;
        for(int j=1;j<=3;j++) fl|=(w[i][j]>0);
        if(!fl)
        {
            if(w[i][4]) return false;
            continue;
        }
        int g=0;
        for(int j=1;j<=3;j++) g=__gcd(g,w[i][j]);
        if(w[i][4]%g!=0) return false;
    }
    return true;
}
void solve()
{  
    init(S.a),init(S.b),init(S.c); 
    init(T.a),init(T.b),init(T.c);

    tri p=S,C;
    C.a={-(int)1e18,0};
    if(sam(p,T)) C=p;
    else
    {
        p=rev2(p);
        if(sam(p,T)) C=p;
        else
        {
            p=S,p=rev1(p);
            if(sam(p,T)) C=p;
            else
            {
                p=S,p=rev3(p);
                if(sam(p,T)) C=p;
                else
                {
                    p=rev1(p);
                    if(sam(p,T)) C=p;
                    else
                    {
                        p=S,p=rev1(p),p=rev3(p);
                        if(sam(p,T)) C=p;
                    }
                }
            }
        }
    }
    if(C.a[0]<=-1e18) return printf("No"),void();
    a2 t=dif(C.a,T.a);

    w[1][4]=t[0],w[2][4]=t[1];

    tri u=rev1(C);
    t=dif(u.a,C.a);
    
    w[1][1]=t[0],w[2][1]=t[1];

    u=rev2(C);
    t=dif(u.b,C.b);
    w[1][2]=t[0],w[2][2]=t[1];

    u=rev3(C);
    t=dif(u.c,C.c);
    w[1][3]=t[0],w[2][3]=t[1];

    if(check()) printf("Yes\n");
    else printf("No\n");
}
signed main()
{
    int T=read();
    while(T--) solve();
    return 0;
}