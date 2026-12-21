#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int T; 
string a,b;
int cnt1[30],cnt2[30];
int main(){
	cin >> T;
	string ans="";
	while(T--){
		cin >> a >> b;
		for (int i=0;i<=26;i++) cnt1[i]=cnt2[i]=0;
		if ((a.length()-b.length())&1){
			ans+="0";
			continue;
		}
		int n=a.length(),m=b.length();
		a=' '+a;b=' '+b;
		for (int i=1;i<=n;i++){
			cnt1[a[i]-'a']++;
		}
		for (int i=1;i<=m;i++){
			cnt2[b[i]-'a']++;
		}
		bool flag=1;
		for (int i=0;i<26;i++){
			if ((cnt1[i]&1)&&!(cnt2[i]&1)) flag=0;
			if (!(cnt1[i]&1)&&(cnt2[i]&1)) flag=0;
			if (!flag) break;
		}
		if(flag) ans+="1";
		else ans+="0";
		
	}
	cout << ans; 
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
