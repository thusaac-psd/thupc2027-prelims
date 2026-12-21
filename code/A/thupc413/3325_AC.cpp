#include<bits/stdc++.h>
using namespace std;
#define RI int
inline int read() {
	RI x=0,w=0; char ch=0;
	while(!isdigit(ch)) w|=ch=='-',ch=getchar();
	while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return w?-x:x;
}
const int MAXN=1e6+10;
char a[MAXN], b[MAXN];
bool pd[26]; int N, M; 
inline void solve() {
	scanf("%s%s",a+1,b+1);
	N=strlen(a+1), M=strlen(b+1);
	memset(pd,0,sizeof pd);
	for(RI i=1;i<=N;i++) pd[a[i]-'a']^=1;
	for(RI i=1;i<=M;i++) pd[b[i]-'a']^=1;
	for(RI i=0;i<26;i++) if(pd[i]) return putchar('0'), void();
	putchar('1');
}
signed main() {
	// freopen("a.in","r",stdin);
	int t=read(); while(t--) solve(); 
	return puts(""), 0;
}