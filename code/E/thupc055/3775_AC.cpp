#include <bits/stdc++.h>
#define ll long long
#define ull unsigned ll
using namespace std;

mt19937_64 mt(time(0));
ull cf[100005],co[100005];
map<ull,ll> mp;

int main(){
	ll n;
	cin >> n;
	cout<<(n+1)/2<<endl;
	ll d=(n+1)/2;
	for (ll i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<< i+d-1<<endl;
		co[i]=mt();
		cf[i]+=co[i],cf[i+d]-=co[i];
	} 
	string s;
	cin >> s;
	s='*'+s;
	ull sm=0;
	for (ll i=1;i<=d;i++){
		if (s[i]=='1')sm+=co[i];
	}
	for (ll i=1;i<=n;i++){
		cf[i]+=cf[i-1];
		mp[cf[i]]=i;
	}
	cout<< mp[sm]<<"\n";
	return 0;
}

/*
　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　　
　■■■■■　　　　　■■　　　　　　■■■　　　　　■■■　　　■　　　　■　　　　　■　　　　　■■■■　　　　■■■■　　
　■　　　■■　　　　■■　　　　　■　　■■　　　■　　■■　　■　　　　■　　　　■■　　　　　■　　■■　　■■　　■　　
　■　　　　■　　　　■■　　　　■　　　　■　　■　　　　■　　　■　　■　　　　■■■　　　　■■　　■■　　■　　　■■　
　■　　　　■　　　　■■　　　　■　　　　■　　■　　　　■　　　■　　■　　　　　■■　　　　■　　　■■　　　　　　■■　
　■　　　　■　　　　■■　　　　■　　　　　　　■　　　　　　　　　■■　　　　　　■■　　　　　　　　■■　　　　　　■　　
　■　　　■■　　　　■■　　　　■　　■■■　　■　　■■■　　　　■■　　　　　　■■　　　　　　　■■　　　　　■■■　　
　■■■■■　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　　■■　　　　　　　　■■　
　■　　　　　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　■■　　　　　　　　　　■　
　■　　　　　　　　　■■　　　　■　　　　■　　■　　　　■　　　　■■　　　　　　■■　　　　　■　　　　　　■　　　■■　
　■　　　　　　　　　■■　　　　■■　　■■　　■■　　■■　　　　■■　　　　　　■■　　　　■　　　　　　　■■　　■■　
　■　　　　　　　　　■■　　　　　　■■■■　　　　■■■■　　　　■■　　　　　　■■　　　　■■■■■■　　　■■■■　　
*/
