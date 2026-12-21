#include<bits/stdc++.h>
using namespace std;
const int N=1e6+5;
char s[N],t[N];
int n,m;
int ch[26];
void solve(){
	scanf("%s%s",s+1,t+1);
	n=strlen(s+1);
	m=strlen(t+1);
	for(int i=1;i<=n;++i)
		ch[s[i]-'a']^=1;
	for(int i=1;i<=m;++i)
		ch[t[i]-'a']^=1;
	bool ok=1;
	for(int i=0;i<26;++i)
		if(ch[i])ok=0;
	printf("%d",ok);
	memset(ch,0,sizeof(ch));
}
int main(){
	int T;cin>>T;
	while(T--)solve();	
}