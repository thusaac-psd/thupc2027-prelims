#include<bits/stdc++.h>
using namespace std;
#define RI int
inline int read() {
	RI x=0,w=0; char ch=0;
	while(!isdigit(ch)) w|=ch=='-',ch=getchar();
	while(isdigit(ch)) x=(x<<1)+(x<<3)+(ch^48),ch=getchar();
	return w?-x:x;
}
const int MAXN=1e5+10;
int N, M, len, L[MAXN], R[MAXN]; char s[MAXN];
signed main() {
	N=read(); 
	M=(N+1)/2, len=N/2; printf("%d\n",M), fflush(stdout);
	for(RI i=1;i<=M;i++) L[i]=i, R[i]=i+len-1;
	for(RI i=1;i<=M;i++) printf("%d %d\n",L[i],R[i]), fflush(stdout);
	scanf("%s",s+1); bool flag=0;
	for(RI i=1;i<=M;i++) if(s[i]=='1') flag=1;
	if(!flag) return printf("%d\n",N), fflush(stdout), 0;
	int pos=N/2;
	if(s[M]=='1') {
		for(RI i=M;i>=1;i--) if(s[i]=='0') { pos=R[i]+1; break ; }
	}
	else {
		for(RI i=1;i<=M;i++) if(s[i]=='0') { pos=L[i]-1; break ; }
	}
	printf("%d\n",pos), fflush(stdout); 
	return 0;
}