#include<bits/stdc++.h>
#define ll long long
using namespace std;
template<typename T> inline void read(T &x){
	T w=1;
	x=0;
	char c=getchar();
	while(!isdigit(c)){
		if(c=='-') w=-1;
		c=getchar();
	}
	while(isdigit(c)) x=(x<<1)+(x<<3)+(c^48),c=getchar();
	x*=w;
}
template<typename T> inline void write(T x){
	if(x<0) putchar('-'),x=(~x)+1;
	if(x>9) write(x/10);
	putchar(x%10^48);
}
const int N=1e6+10;
char s[N],t[N];
int n,m,sum[30],sum2[30];
void solve(){
	scanf("%s%s",s+1,t+1);
	n=strlen(s+1),m=strlen(t+1);
	if((n&1)!=(m&1)){
		putchar('0');
		return ;	
	}
	for(int i=0;i<26;++i) sum[i]=sum2[i]=0;
	for(int i=1;i<=n;++i) sum[s[i]-'a']++;
	for(int i=1;i<=m;++i) sum2[t[i]-'a']++;
	bool fl=1;
	for(int i=0;i<26;++i) fl&=((sum[i]&1)==(sum2[i]&1));
	write(fl);
}
int main(){
//#ifndef LOCAL
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
//#endif
	int T;
	read(T);
	while(T--) solve();
	return 0;
}

