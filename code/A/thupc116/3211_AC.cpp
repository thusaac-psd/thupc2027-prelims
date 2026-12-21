//我坐好了
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
int a,b;
string s1,s2;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>s1>>s2;
		a=b=0;
		for(char c:s1)
			a^=(1<<(c-'a'));
		for(char c:s2)
			b^=(1<<(c-'a'));
		cout<<(a==b);
	}
	return 0;
}
/*
ab
aaba
ababa

*/