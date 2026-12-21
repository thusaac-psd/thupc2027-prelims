#include<bits/stdc++.h>
using namespace std;

#define N 26 

int cnt1[N],cnt2[N];
void solve(){
	string a,b;
	cin>>a>>b;
	memset(cnt1,0,sizeof cnt1);memset(cnt2,0,sizeof cnt2);
	
	for(int i=0;i<a.size();i++){
		cnt1[a[i]-'a']++;
	}
	for(int i=0;i<b.size();i++){
		cnt2[b[i]-'a']++;
	}
	
	bool flag=true;
	for(int i=0;i<26;i++){
		if((cnt1[i]^cnt2[i])&1==1){
			flag=false;
		}
	}
	cout<<flag;
	return;
}

int main(){
	ios::sync_with_stdio(false);
	
	int t;
	cin>>t;
	while(t--){
		solve();
	}
	return 0;
} 
/*

*/