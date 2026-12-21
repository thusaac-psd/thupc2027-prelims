#include<bits/stdc++.h>
#include<cassert>

#define len(G) (LL)(G).size()
#define all(G) (G).begin(),(G).end()
#define ar(n) array<LL,n>

using namespace std;

using LL=long long;
using i128=__int128;
using ar=array<LL,2>;
using Poly=vector<LL>;

template<class T>
using ilist=initializer_list<T>;

mt19937_64 rnd(random_device{}());

constexpr LL N=2e5+9,I=61,J=39;

LL n;
LL a[N];

template<class T>
inline void read(T &x)
{
	x=0;int w=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')w=-1;	c=getchar();}
	while(isdigit(c)){x=x*10+(c^'0');	c=getchar();}
	if(w==-1)	x=-x;
}
template<class T,class... Args>
inline void read(T &x,Args &...args)
{
	read(x),read(args...);
}

void solve()
{
	read(n);
	LL sum=0;
	for(LL k=1;k<=n;++k)
	{
		read(a[k]);
		sum+=a[k];
	}

	array<array<Poly,J>,I> G;

	for(LL k=1;k<=n;++k)
	{
		if(sum%a[k])
		{
			puts("No");
			return;
		}

		LL t=sum/a[k];
		LL i=0,j=0;
		while(t%2==0)
		{
			++i;
			t/=2;
		}
		while(t%3==0)
		{
			++j;
			t/=3;
		}

		if(t>1)
		{
			puts("No");
			return;
		}

		G[i][j].push_back(k);
	}

	vector<Poly> ans;

	for(LL i=I-1;i>=1;--i)
	{
		Poly x(J+5),y(J+5);

		y[0]=0;
		for(LL j=0;j<J-1;++j)
		{
			LL t=len(G[i][j])-3*y[j];
			y[j+1]=(t<=0?-t:t%2);
			x[j]=(t+y[j+1])/2;
		}

		if(y[J-1]>0)
		{
			puts("No");
			return;
		}

		for(LL j=J-1;j>=0;--j)
		{
			if(j)
			{
				for(LL k=1;k<=y[j];++k)
				{
					Poly H;
					for(LL l=1;l<=3;++l)
					{
						H.push_back(G[i][j].back());
						G[i][j].pop_back();
					}
					sort(all(H));
					ans.push_back(H);

					G[i][j-1].push_back(H[0]);
				}
			}

			for(LL k=1;k<=x[j];++k)
			{
				Poly H;
				for(LL l=1;l<=2;++l)
				{
					H.push_back(G[i][j].back());
					G[i][j].pop_back();
				}
				sort(all(H));
				ans.push_back(H);

				G[i-1][j].push_back(H[0]);
			}

			assert(G[i][j].empty());
		}
	}

	for(LL j=J-1;j>=1;--j)
	{
		while(len(G[0][j])>=3)
		{
			Poly H;
			for(LL l=1;l<=3;++l)
			{
				H.push_back(G[0][j].back());
				G[0][j].pop_back();
			}
			sort(all(H));
			ans.push_back(H);

			G[0][j-1].push_back(H[0]);
		}
		if(len(G[0][j]))
		{
			puts("No");
			return;
		}
	}

	puts("Yes");

	printf("%lld\n",len(ans));
	for(auto &H:ans)
	{
		printf("%lld ",len(H));
		for(auto &x:H)
			printf("%lld ",x);
		puts("");
	}
}

int main()
{
	LL T;
	read(T);
	while(T--)	solve();
	return 0;
}