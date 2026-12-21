#include<bits/stdc++.h>
#define ll long long
#define ull unsigned ll
using namespace std;
const int N=5e5+100,inf=1e9;
string a,b;
int pa[1000],pb[1000];
void solve(){
	cin>>a>>b;
	for(int i='a';i<='z';i++)pa[i]=pb[i]=0;
	for(char c:a){
		pa[c]++;
	}
	for(char c:b){
		pb[c]++;
	}
	for(int i='a';i<='z';i++){
		if((pa[i]^pb[i])&1){
			cout<<0;
			return;
		}
	}
	cout<<1;
}
signed main(){
	ios::sync_with_stdio(false);cin.tie(nullptr),cout.tie(nullptr);
	int t;cin>>t;
	while(t--)solve();
	return 0;
}
/*
g++ a.cpp -o a -std=c++14 -O2 -Wall -Wextra -Wshadow -Wconversion
./a < a.in > a.out
*/