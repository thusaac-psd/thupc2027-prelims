#include<bits/stdc++.h>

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

// constexpr LL N=;

LL n;

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	cin>>n;
	LL m=(n+1)/2;

	cout<<m<<endl;

	for(LL i=1;i<=m;++i)
	{
		cout<<i<<" "<<i+m-1<<endl;
	}
	
	string s;
	cin>>s;
	s="0"+s;
	for(auto &c:s)
		c-='0';
	
	if(s[1])
	{
		LL p=m;
		for(LL i=1;i<=m;++i)
		{
			if(s[i]==0)
			{
				p=i-1;
				break;
			}
		}
		cout<<p<<endl;
	}
	else
	{
		LL p=n;
		for(LL i=1;i<=m;++i)
		{
			if(s[i])
			{
				p=i+(m-1);
				break;
			}
		}
		cout<<p<<endl;
	}

	return 0;
}