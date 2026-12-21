#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
const int N=1e6+5;
char a[N],b[N],ta[N],tb[N];
int n,m,la,lb,ca[26],cb[26];
void solve(){
	scanf("%s%s",a+1,b+1);
	n=strlen(a+1),m=strlen(b+1);
	for(int i=0;i<26;++i)ca[i]=cb[i]=0;
	for(int i=1;i<=n;++i)ca[a[i]-'a']++;
	for(int i=1;i<=m;++i)cb[b[i]-'a']++;
	bool flag(1);
	for(int i=0;i<26;++i)
		if(ca[i]%2!=cb[i]%2)flag=0;
	putchar(flag?'1':'0');
}
int main(){
	int _;
	scanf("%d",&_);
	while(_--)solve();
	return 0;
}