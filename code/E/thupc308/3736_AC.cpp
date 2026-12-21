// Author: YE Minghan
#include<bits/stdc++.h>
using namespace std;
#ifdef DEBUG
#include "E:/templates/debug.h"
#else
#define dbg(...) (void)0
#define here (void)0
#endif
using ll=long long;
using VI=vector<int>;
using PII=pair<int,int>;
#define endl '\n'
#define PB emplace_back
#define PPB pop_back
#define MP make_pair
#define ALL(Name) Name.begin(),Name.end()
#define GI greater<int>
#define fi first
#define se second

const int N=100005;


int main()
{
	ios::sync_with_stdio(false),cin.tie(nullptr);
	// int _;cin>>_;while(_--)

	int n;
	cin>>n;
	int k=(n+1)/2;
	cout<<k<<endl;
	for(int i=1;i<=k;i++)cout<<i<<" "<<i+k-1<<endl;
	cout.flush();
	string s;cin>>s;
	if(s[0]=='0')
	{
		for(int i=k-1;~i;i--)
			if(s[i]=='0'){cout<<k+i+1<<endl;break;}
	}
	else
	{
		for(int i=0;i<=k;i++)
			if(i==k||s[i]=='0'){cout<<i<<endl;break;}
	}
	cout.flush();

	return 0;
}
