#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef double db;
mt19937_64 mrd(time(0));
ll trans(string s){
	ll ans=0;
	for(char c:s){
		ans^=(1<<(c-'a'));
	}
	return ans;
}
string s1,s2;
int t;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>t;
	while(t--){
		cin>>s1>>s2;
		cout<<(trans(s1)==trans(s2)?1:0);
	}
	return 0;
}
/*
ab->aaba->bababa->ba
aa->abab->bb
bb->aa
aaa->a

*/