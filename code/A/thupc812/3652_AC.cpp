#include<bits/stdc++.h>
using namespace std;
#define int long long
#define PII pair<int,int>
const int N=1e5+5;
int t;
string a,b;
int cnt[N];
signed main(){
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		for(int i=0;i<26;i++)cnt[i]=0;
		for(int i=0;i<a.size();i++){
			cnt[a[i]-'a']++;
		}
		for(int i=0;i<b.size();i++){
			cnt[b[i]-'a']--;
		} 
		bool flag=0;
		for(int i=0;i<26;i++){
			if(cnt[i]%2!=0)
			{	
				flag=1;
				cout<<"0";
				break;
			}
		}
		if(!flag)cout<<"1";
	}
	return 0;
}