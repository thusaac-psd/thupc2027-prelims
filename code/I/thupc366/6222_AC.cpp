#include<bits/stdc++.h>
#include<bits/extc++.h>
using namespace std;
#define int long long
#define double long double
#define uint unsigned int
#define intt __int128
#define pbds __gnu_pbds
#define mpr make_pair
#define endl '\n'

inline int read()
{
	int x = 0,f = 1;
	char ch = getchar();
	while('0'>ch||ch>'9')
	{
		if(ch=='-')
		{
			f = -1;
		}
		ch = getchar();
	}
	while('0'<=ch&&ch<='9')
	{
		x = (x<<3) + (x<<1) + (ch ^ 48);
		ch = getchar();
	}
	return x * f;
}

const int inf = 1e18;

struct node
{
	pair<int,int> p[3];
}u,v,f[10];

inline node clac(node vul,int it)
{
	int x = (it + 1) % 3,y = (it + 2) % 3;
	auto [a,b] = vul.p[it];node tmp = vul;
	tmp.p[x] = vul.p[x],tmp.p[y] = vul.p[y];
	tmp.p[it] = {vul.p[x].first+vul.p[y].first-vul.p[it].first,vul.p[x].second+vul.p[y].second-vul.p[it].second};
	return tmp;
}

pair<int,int> operator+(pair<int,int> x,pair<int,int> y)
{
	return {x.first+y.first,x.second+y.second};
}

pair<int,int> operator-(pair<int,int> x,pair<int,int> y)
{
	return {x.first-y.first,x.second-y.second};
}

inline int mul(pair<int,int> x,pair<int,int> y)
{
	return x.first * y.second - x.second * y.first;
}

signed main()
{
	cerr<<fixed<<setprecision(6);
	auto START = chrono::high_resolution_clock::now();
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	for(int T = read();T;T--)
	{
		for(int i = 0;i<3;i++)
		{
			u.p[i] = {read(),read()};
		}
		for(int i = 0;i<3;i++)
		{
			v.p[i] = {read(),read()};
		}
		f[0] = u,f[1] = clac(u,0),f[2] = clac(u,1),f[3] = clac(u,2);
		f[4] = clac(clac(u,0),1),f[5] = clac(clac(u,0),2);
		f[6] = clac(clac(u,1),0),f[7] = clac(clac(u,1),2);
		f[8] = clac(clac(u,2),0),f[9] = clac(clac(u,2),1);
		bool falg = 0;
		auto a = v.p[1] - v.p[0],b = v.p[2] - v.p[0];
		for(int i = 0;i<10;i++)
		{
			auto A = f[i].p[1] - f[i].p[0],B = f[i].p[2] - f[i].p[0];
			if(A==a&&B==b)
			{
				pair<int,int> d = v.p[0] - f[i].p[0];
				int P = mul(a,d),Q = mul(d,b),R = mul(a,b);
				if(P%R==0&&Q%R==0)
				{
					falg |= (((P/R) - (Q/R)) % 3 + 3) % 3 == 0;
				}
			}
		}
		cout<<(falg?"YES":"NO")<<endl;
	}
	auto END = chrono::high_resolution_clock::now();
	chrono::duration<double> ELAPSED = END - START;
	cerr<<"Use Time: "<<ELAPSED.count()<<" seconds."<<endl;
	return 0;
}