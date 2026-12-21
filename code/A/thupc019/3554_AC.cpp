#include<bits/stdc++.h>
#define N 100005
#define ll long long
using namespace std;
void solve(){
	map<char,int>ma;
	string a,b;
	cin>>a>>b;
	for(auto vv:a)ma[vv]++;
	for(auto vv:b)ma[vv]++;
	for(auto vv:ma)if(vv.second%2!=0){
		cout<<0;
		return;
	}cout<<1;
} 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int t=1;
	cin>>t;
	while(t--)solve();
	return 0;
} 