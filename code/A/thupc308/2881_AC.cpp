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



int main()
{
	ios::sync_with_stdio(false),cin.tie(nullptr);
	int _;cin>>_;while(_--)
{
	string A,B;
	int a[26]={},b[26]={};
	
	cin>>A>>B;
	for(char x:A)a[x-'a']++;
	for(char x:B)b[x-'a']++;
	
	bool ok=1;
	for(int i=0;i<26;i++)
		if((a[i]&1)!=(b[i]&1)){ok=0;break;}
	cout<<ok;
}

	return 0;
}
