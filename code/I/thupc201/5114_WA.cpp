#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <queue>
#define fop(name) freopen(name".in","r",stdin),freopen(name".out","w",stdout)
typedef unsigned long long ull;
typedef long long ll;
typedef std::pair<ll,ll> pll;
typedef __int128_t i128;
int main()
{
	ull T;
	scanf("%llu",&T);
	while(T--)
	{
		pll p[3],q[3];
		ull rk[3];
		auto check=[&]()->bool
		{
			pll dif[3];
			for(ull i(0);i<3;++i)
				dif[i]=pll(q[rk[i]].first-p[i].first,q[rk[i]].second-p[i].second);
			if(dif[0]!=dif[1]||dif[1]!=dif[2]) return 0;
			pll d1(p[1].first-p[0].first,p[1].second-p[0].second);
			pll d2(p[2].first-p[0].first,p[2].second-p[0].second);
			// need dif = p d1 + q d2
			// difx=p d1x + q d2x
			// dify=p d1y + q d2y
			// d1y difx = p d1xd1y + q d2x d1y
			// d1x dify = p d1xd1y + q d1x d2y
			// d1y difx - q d2x d1y = d1x dify - q d1x d2y
			// d1y difx - d1x dify = q (d2x d1y - d1x d2y)
			i128 tmp=d2.first*d1.second-d1.first*d2.second;
			// fprintf(stderr,"%lld %lld %lld %lld\n",d1.first,d1.second,d2.first,d2.second);
			if(tmp==0) exit(-1); // p0,p1,p2 on line
			i128 tmp2=d1.second*dif[0].first-d1.first*dif[0].second;
			if(tmp2%tmp!=0) return 0;
			i128 y=tmp2/tmp;
			i128 x;
			if(d1.first==0)
			{
				i128 pd1y=dif[0].second-y*d2.second;
				if(pd1y%d1.second!=0) return 0;
				x=pd1y/d1.second;
			}
			else
			{
				i128 pd1x=dif[0].first-y*d2.first;
				if(pd1x%d1.first!=0) return 0;
				x=pd1x/d1.first;
			}
			ull rk2[3]={0,1,2};
			rk2[0]=(ull)((x-y%3+3)%3);
			rk2[1]=(ull)((x-y%3+4)%3);
			rk2[2]=(ull)((x-y%3+5)%3);
			if(rk[0]!=rk2[0]) return 0;
			if(rk[1]!=rk2[1]) return 0;
			if(rk[2]!=rk2[2]) return 0;
			return 1;
		};
		auto check0=[&]()
		{
			rk[0]=0,rk[1]=1,rk[2]=2;
			if(check()) return 1;
			std::swap(rk[0],rk[1]); // 1 0 2
			if(check()) return 1;
			std::swap(rk[0],rk[2]); // 2 0 1
			if(check()) return 1;
			std::swap(rk[0],rk[1]); // 0 2 1
			if(check()) return 1;
			std::swap(rk[0],rk[2]); // 1 2 0
			if(check()) return 1;
			std::swap(rk[0],rk[1]); // 2 1 0
			if(check()) return 1;
			return 0;
		};
		for(ull i(0);i<3;++i) scanf("%lld%lld",&p[i].first,&p[i].second);
		for(ull i(0);i<3;++i) scanf("%lld%lld",&q[i].first,&q[i].second);
		if(check0()) { puts("Yes"); continue; }
		p[0].first=p[1].first+p[2].first-p[0].first;
		p[0].second=p[1].second+p[2].second-p[0].second;
		if(check0()) { puts("Yes"); continue; }
		puts("No");
	}
	return 0;
}
/*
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