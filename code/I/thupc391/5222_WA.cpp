#include<cstdio>
#include<cstdlib>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<cmath>
#include<vector>
using namespace std;
long long a[3],b[3],c[3],d[3],e[3],f[3];
int p[3],q[3];
struct group
{
    long long val3,val4,val5;
    void add(long long x,long long y)
    {
        long long val1,val2;
        val1=x;
        val2=y;
        if (val1<0)
        {
            val1*=-1;
            val2*=-1;
        }
        for (;val1;swap(val1,val3))
        {
            val4-=val3/val1*val2;
            val3%=val1;
            swap(val2,val4);
        }
        val5=__gcd(val5,abs(val2));
    }
    bool ask(long long x,long long y)
    {
        long long val1,val2;
        val1=x;
        val2=y;
        if (val3)
        {
            if (val1%val3) return 0;
            val2-=val1/val3*val4;
        }
        else if (val1) return 0;
        if (val5) return !(val2%val5);
        if (val2) return 0;
        return 1;
    }
}ds;
int main()
{
	int T,i;
	bool ans;
	long long x,y;
	for (scanf("%d",&T);T;T--)
	{
		for (i=0;i<3;i++) scanf("%lld%lld",&a[i],&b[i]);
		for (i=0;i<3;i++) scanf("%lld%lld",&c[i],&d[i]);
		for (i=0;i<3;i++) p[i]=i;
		ans=0;
		ds.val3=ds.val4=ds.val5=0;
		ds.add(a[0]*2-a[1]-a[2],b[0]*2-b[1]-b[2]);
		ds.add(a[1]*2-a[0]-a[2],b[1]*2-b[0]-b[2]);
		ds.add(a[2]*2-a[0]-a[1],b[2]*2-b[0]-b[1]);
		do
		{
			for (i=0;i<3;i++) e[i]=a[i];
			for (i=0;i<3;i++) f[i]=b[i];
			for (i=0;i<3;i++) q[i]=p[i];
			if (q[0]>q[1])
			{
				e[2]=e[0]+e[1]-e[2];
				f[2]=f[0]+f[1]-f[2];
				swap(q[0],q[1]);
			}
			if (q[0]>q[2])
			{
				e[1]=e[0]+e[2]-e[1];
				f[1]=f[0]+f[2]-f[1];
				swap(q[0],q[2]);
			}
			if (q[1]>q[2])
			{
				e[0]=e[1]+e[2]-e[0];
				f[0]=f[1]+f[2]-f[0];
				swap(q[1],q[2]);
			}
			x=c[0]-e[0];
			if (x!=c[1]-e[1]||x!=c[2]-e[2]) continue;
			y=d[0]-f[0];
			if (y!=d[1]-f[1]||y!=d[2]-f[2]) continue;
			if (ds.ask(x,y)) ans=1;
		}while (next_permutation(p,p+3));
		if (ans) printf("Yes\n");
		else printf("No\n");
	}
	return 0;
}
//https://haoba.vip/d/cspjs/record/6a19a762fd1f5c8abee83d97