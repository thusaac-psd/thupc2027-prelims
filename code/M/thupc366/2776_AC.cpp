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

signed main()
{
	cerr<<fixed<<setprecision(6);
	auto START = chrono::high_resolution_clock::now();
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	cout<<"Mirror"<<endl;
	auto END = chrono::high_resolution_clock::now();
	chrono::duration<double> ELAPSED = END - START;
	cerr<<"Use Time: "<<ELAPSED.count()<<" seconds."<<endl;
	return 0;
}