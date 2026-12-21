#include<bits/stdc++.h>
using namespace std;
int t,cnt[35];
string a,b;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--){
	cin>>a>>b;
	for(int i=0;i<26;i++)cnt[i]=0;
	if(a.size()%2!=b.size()%2){cout<<"0";continue;}
	for(int i=0;i<a.size();i++)cnt[a[i]-'a']++;
	for(int i=0;i<b.size();i++)cnt[b[i]-'a']--;
	bool fl=0;
	for(int i=0;i<b.size();i++)if(cnt[i]%2)fl=1;
	if(fl)cout<<"0";else
	cout<<"1";
	}
	return 0;
}