#include<bits/stdc++.h>
using namespace std;
#define int long long

int n;
string a,b;
int ton[30];
void sol(){
	for(int i = 0;i < 26;i++){
		ton[i] = 0;
	}
	cin >> a >> b;
	for(int i = 0;i < a.size();i++){
		ton[a[i]-'a']++;
	}
	for(int i = 0;i < b.size();i++){
		ton[b[i]-'a']--;
	}
	for(int i = 0;i < 26;i++){
		if(ton[i]%2 != 0){
			cout << 0;
			return;
		}
	}
	cout << 1;
}
signed main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin >> n;
	while(n--){
		sol();
	} 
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