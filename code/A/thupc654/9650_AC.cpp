#include<bits/stdc++.h>
using namespace std;
int t;
string a,b;

int main(){
	cin>>t;
	while(t--){
		cin>>a>>b;
		long long s=0;
		for(int i=0;i<a.size();i++)s^=1<<(a[i]-'a');
		for(int i=0;i<b.size();i++)s^=1<<(b[i]-'a');
		cout<<(s==0);
	}	
	return 0;
}

/*
10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a
*/