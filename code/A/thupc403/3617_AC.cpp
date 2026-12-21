#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,cnt[30];
string a,b;
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--){
		for(int i=0;i<26;i++){
			cnt[i]=0;
		}
		cin>>a>>b;
		for(int i=0;i<a.length();i++){
			cnt[a[i]-'a']^=1;
		}
		for(int i=0;i<b.length();i++){
			cnt[b[i]-'a']^=1;
		}
		bool flag=0;
		for(int i=0;i<26;i++){
			flag|=cnt[i];
		}
		flag^=1;
		cout<<flag;
	}
	return 0;
}