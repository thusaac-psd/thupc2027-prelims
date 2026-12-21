#include<bits/stdc++.h>
using namespace std;
const int maxn=1000005;
int T,n,m,cnt1[26],cnt2[26];
char A[maxn],B[maxn];
namespace dhcio{
	inline int read(){
		char ch=getchar();int ret=0,f=1;
		while(ch<'0'||ch>'9'){if(ch=='-') f=-f;ch=getchar();}
		while(ch>='0'&&ch<='9') ret=(ret<<3)+(ret<<1)+(ch&15),ch=getchar();
		return ret*f;
	}
	inline void write(int x){
		if(x<0) x=-x,putchar('\n');
		if(x>9) write(x/10);
		putchar('0'+x%10);
	}
}
using namespace dhcio;
void solve(){
	scanf("%s%s",A+1,B+1);
	n=strlen(A+1),m=strlen(B+1);
	for(int i=0;i<26;i++) cnt1[i]=cnt2[i]=0;
	for(int i=1;i<=n;i++) cnt1[A[i]-'a']++;
	for(int i=1;i<=m;i++) cnt2[B[i]-'a']++;
	for(int i=0;i<26;i++)
	  if(cnt1[i]%2!=cnt2[i]%2){putchar('0');return;}
	putchar('1');
}
int main(){
	T=read();
	while(T--) solve();
	return 0;
}