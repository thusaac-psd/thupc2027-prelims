#include<bits/stdc++.h>
using namespace std;
const int N=1000005;
char s[N];
int n,a[30],b[30];
void work(){
	memset(a,0,sizeof a);
	memset(b,0,sizeof b);
	scanf("%s",s+1),n=strlen(s+1);
	for(int i=1;i<=n;++i) ++a[s[i]-'a'];
	scanf("%s",s+1),n=strlen(s+1);
	for(int i=1;i<=n;++i) ++b[s[i]-'a'];
	for(int i=0;i<26;++i)
		if((a[i]^b[i])&1){
			putchar('0');
			return;
		}
	putchar('1');
}
int main(){
	// freopen("A.in","r",stdin);
	int T;
	scanf("%d",&T);
	while(T--) work();
	return 0;
}