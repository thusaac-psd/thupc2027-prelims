#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
#define inf 1e18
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
int a[50],b[50];
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int t;
	cin>>t;
	while(t--){
		for(int i=0;i<=30;i++){
			a[i]=0;
			b[i]=0;
		}
		string s1,s2;
		cin>>s1>>s2;
		for(int i=0;i<s1.size();i++){
			int x=s1[i]-'a'+1;
			a[x]++;
		}
		for(int i=1;i<=26;i++){
			a[i]=a[i]%2;
		}
		for(int i=0;i<s2.size();i++){
			int x=s2[i]-'a'+1;
			b[x]++;
		}
		for(int i=1;i<=26;i++){
			b[i]=b[i]%2;
		}
		bool ans=true;
		for(int i=1;i<=26;i++){
			if(a[i]!=b[i])ans=false;
		}
		if(ans)cout<<1;
		else cout<<0;
	}
	cout<<endl;
}