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

string a,b;


void solve()
{
	cin>>a>>b;
	vector<LL> ca(26),cb(26);
	for(auto c:a)
		++ca[c-'a'];
	for(auto c:b)
		++cb[c-'a'];
	
	bool ok=1;
	for(LL j=0;j<26;++j)
		if((ca[j]-cb[j])%2)
			ok=0;
	
	cout<<ok;
}

int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	
	LL T;
	cin>>T;
	while(T--)	solve();
	return 0;
}