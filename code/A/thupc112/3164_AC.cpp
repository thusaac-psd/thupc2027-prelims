#include<bits/stdc++.h>
using namespace std;
#define fr(i,a,b) for(int i=(a);i<=(b);++i)
#define rp(i,a,b) for(int i=(a);i>=(b);--i)
const int N=1e6+5;
int T,n,m,t[30];char s[N],c[N];
inline void work() {
	scanf("%s%s",s+1,c+1);n=strlen(s+1),m=strlen(c+1);
	fr(i,0,25) t[i]=0;
	fr(i,1,n) ++t[s[i]-'a'];
	fr(i,1,m) ++t[c[i]-'a'];
	fr(i,0,25) if(t[i]&1) return putchar('0'),void();
	putchar('1');
	return ;
}
int main() {
	scanf("%d",&T);
	while(T--) work();
	printf("\n");
	return 0;
}