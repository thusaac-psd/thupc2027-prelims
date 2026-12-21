#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll N=2e6+10;
ll T,s1[30],s2[30];
string a,b,ans;
int main(){
	cin>>T;
	while(T--){
		cin>>a>>b;
		for(ll i=0;i<30;i++) s1[i]=s2[i]=0;
		if(a.size()%2!=b.size()%2){
			ans+='0'; continue;
		}
		for(auto c:a) s1[c-'a']++;
		for(auto c:b) s2[c-'a']++;
		for(ll i=0;i<=26;i++){
			if(s1[i]%2!=s2[i]%2){
				ans+='0'; break;
			}
			if(i==26) ans+='1';
		}
	}
	cout<<ans;
	return 0;
}
