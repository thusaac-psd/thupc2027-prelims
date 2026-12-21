#include<bits/stdc++.h>
using namespace std;

#ifdef LOCAL
#define debug(x) cerr<<#x<<" = "<<(x)<<"\n";
#else
#define debug(x)
#endif
#define ll long long
#define PII pair<int,int>
#define PLL pair<ll,ll>
#define vct vector
#define pb push_back
#define int long long

#ifdef LOCAL
bool ____st;
#endif

PII x,y,z,X,Y,Z;

void solve()
{
	cin>>x.first>>x.second>>y.first>>y.second>>z.first>>z.second>>X.first>>X.second>>Y.first>>Y.second>>Z.first>>Z.second;
	vct<PII>a={make_pair(x.first-y.first,x.second-y.second),make_pair(y.first-z.first,y.second-z.second),make_pair(z.first-x.first,z.second-x.second)};
	vct<PII>b={make_pair(X.first-Y.first,X.second-Y.second),make_pair(Y.first-Z.first,Y.second-Z.second),make_pair(Z.first-X.first,Z.second-X.second)};
	sort(a.begin(),a.end());
	sort(b.begin(),b.end());
	if(a!=b)
	{
		cout<<"NO\n";
		return;
	}
	if(((x.first+y.first+z.first)%3+3)%3==0)
	{
		if((x.first%3+3)%3!=(X.first%3+3)%3||(y.first%3+3)%3!=(Y.first%3+3)%3||(z.first%3+3)%3!=(Z.first%3+3)%3)
		{
			cout<<"NO\n";
			return;
		}
	}
	if(((x.second+y.second+z.second)%3+3)%3==0)
	{
		if((x.second%3+3)%3!=(X.second%3+3)%3||(y.second%3+3)%3!=(Y.second%3+3)%3||(z.second%3+3)%3!=(Z.second%3+3)%3)
		{
			cout<<"NO\n";
			return;
		}
	}
	multiset<PII>st1,st2;
	st1.insert({(x.first%2+2)%2,(x.second%2+2)%2});
	st1.insert({(y.first%2+2)%2,(y.second%2+2)%2});
	st1.insert({(z.first%2+2)%2,(z.second%2+2)%2});
	st1.insert({((x.first+y.first+z.first)%2+2)%2,((x.second+y.second+z.second)%2+2)%2});
	st2.insert({(X.first%2+2)%2,(X.second%2+2)%2});
	st2.insert({(Y.first%2+2)%2,(Y.second%2+2)%2});
	st2.insert({(Z.first%2+2)%2,(Z.second%2+2)%2});
	st2.insert({((X.first+Y.first+Z.first)%2+2)%2,((X.second+Y.second+Z.second)%2+2)%2});
	if(st1!=st2)
	{
		cout<<"NO\n";
		return;
	}
	cout<<"YES\n";
}

#ifdef LOCAL
bool ____ed;
#endif

signed main()
{
	// freopen(".in","r",stdin);
	// freopen(".out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
#ifdef LOCAL
	cerr<<(double(&____ed-&____st)/1024/1024)<<"Mib\n";
	double ____ST=clock();
#endif
	int T=1;
	cin>>T;
	while(T--)
	{
		solve();
	}
#ifdef LOCAL
	double ____ED=clock();
	cerr<<'\n'<<(____ED-____ST)/CLOCKS_PER_SEC*1000<<"ms\n";
#endif
	return 0;
}