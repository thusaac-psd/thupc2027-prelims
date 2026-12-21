#include<bits/stdc++.h>
using namespace std;
#define int long long
#define double long double
#define endl '\n'
mt19937_64 rnd(chrono::system_clock::now().time_since_epoch().count());
int cas;
bool tc[26];
string s1,s2;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>cas;
	while(cas--){
		for(int o=0;o<26;o++)tc[o]=0;
		cin>>s1>>s2;
		for(char c:s1)tc[c-'a']^=1;
		for(char c:s2)tc[c-'a']^=1;
		bool fl=1;
		for(int o=0;o<26;o++)fl&=(!tc[o]);
		cout<<fl;
	}
	return 0;
}

