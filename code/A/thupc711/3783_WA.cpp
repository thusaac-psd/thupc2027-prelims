#include<bits/stdc++.h>
#define int long long
using namespace std;
int t,ca[26],cb[26],ans;
string a,b;
bool f;
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b,f=0,ans=0;
		for(int i=0;i<26;i++)ca[i]=cb[i]=0;
		for(int i=0;i<a.size();i++)ca[a[i]-'a']++;
		for(int i=0;i<b.size();i++)cb[b[i]-'a']++;
		for(int i=0;i<26;i++)ca[i]&=1,cb[i]&=1;
		for(int i=0;i<26;i++){
			if(ca[i]&&!cb[i])f=1;
			ans+=cb[i]-ca[i];
		}
//		cout<<ans;
		cout<<((!f)&&(ans%2==0));
	}
} 