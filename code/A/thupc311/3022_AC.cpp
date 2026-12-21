#include<bits/stdc++.h>
using namespace std;
int read(){
	int x;scanf("%d",&x);
	return x;
}
int a[35],b[35]; 
void solve(){
	memset(a,0,sizeof(a));
	memset(b,0,sizeof(b)); 
	string s,s1;
	cin>>s>>s1;
	for(auto a1:s)a[a1-'a']++;
	for(auto a1:s1)b[a1-'a']++;
	for(int i=0;i<26;i++)if((a[i]&1)!=(b[i]&1)){
		printf("0");
		return;
	}
	printf("1");
}
signed main(){
	int t=read();
	while(t--)solve();	
} 