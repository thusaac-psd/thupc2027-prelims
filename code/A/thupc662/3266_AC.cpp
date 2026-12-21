#include <bits/stdc++.h>
#define pb push_back
#define fi first
#define sc second
#define ll long long
using namespace std;

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cout.tie(0);
	int T;
	cin>>T;
	string ans="";
	while(T--){
		string a,b;
		cin>>a>>b;
		int ca[26],cb[26];
		for(int i=0;i<26;i++){
			ca[i]=cb[i]=0;
		}
		for(int i=0;i<a.size();i++){
			ca[a[i]-'a']++;
		}
		for(int i=0;i<b.size();i++){
			cb[b[i]-'a']++;
		}
		int f=1;
		for(int i=0;i<26;i++){
			if(ca[i]%2!=cb[i]%2){
				f=0;
			}
		} 
		ans+=(char)(f+'0');
	} 
	cout<<ans<<endl;
	return 0;
}
