#include<bits/stdc++.h>
#define psb push_back
using namespace std;
typedef long long LL;
inline int read(){
	char ch=getchar();
	while(!isdigit(ch) && ch!='-') ch=getchar();
	int x=0,ff=1; if(ch=='-') ff=-1,ch=getchar();
	while(isdigit(ch)) x=(x<<3) + (x<<1) + (ch^48),ch=getchar();
	return x*ff;
}
const int N=1e6+5;
int n1,n2,m1,m2,tn,s1[27],s2[27]; char a[N],b[N],ans[N];
void vmain(){
	scanf("%s",a+1); n1=strlen(a+1); ++tn;
	scanf("%s",b+1); n2=strlen(b+1);
	for(int i=0;i<26;i++) s1[i]=s2[i]=0;
	for(int i=1;i<=n1;i++) s1[a[i]-'a']++;
	for(int i=1;i<=n2;i++) s2[b[i]-'a']++;
	for(int i=0;i<26;i++){
		s1[i]&=1; s2[i]&=1;
		if(s1[i]!=s2[i]) {ans[tn]='0'; return ;}
	}
	ans[tn]='1';
}
int main(){
	int T=read(); while(T--) vmain();
	for(int i=1;i<=tn;i++) putchar(ans[i]);

	return 0;
}
/*
g++ a.cpp -o a -Wl,--stack=999999999 -Wall -O2 -std=c++17
.\a.exe <1.in > 1.out
*/
