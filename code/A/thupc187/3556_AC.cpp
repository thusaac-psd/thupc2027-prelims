#include<bits/stdc++.h>
using namespace std;

const int MXN = 1e6+3 , CHAR = 26 ;

string a,b;
int t,cnt[CHAR];

int main(){
	cin.tie(0)->sync_with_stdio(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		for(int i=0;i<a.length();i++)
			cnt[a[i]-'a']^=1;
		for(int i=0;i<b.length();i++)
			cnt[b[i]-'a']^=1;
		bool res=true;
		for(int i=0;i<CHAR;i++)
			if(cnt[i]){
				res=false;
				cnt[i]=0;
			}
		cout<<res;
	}
	cout<<"\n";
	return 0;
}