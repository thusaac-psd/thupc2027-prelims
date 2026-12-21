#include<bits/stdc++.h>
#define int long long
using namespace std;
int T;
int s1[30],s2[30];
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		string a,b;
		bool vis=1;
		cin>>a>>b;
		memset(s1,0,sizeof s1);
		memset(s2,0,sizeof s2);
		for(char c:a)s1[c-'a']++;
		for(char c:b)s2[c-'a']++;
		for(int i=0;i<26;i++){
			//cout<<s1[i]<<" "<<s2[i]<<"\n";
			vis&=(!((s1[i]&1)!=(s2[i]&1)));
		}
		cout<<vis;
	}
	return 0;
}