#include<bits/stdc++.h>
using namespace std;
const int N=200000;
int n,m,c,L[N+5],R[N+5];
int d[N+5];
#define gc getchar
char ch;
int main(){
	scanf("%d",&n);
	m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++) L[i]=i,R[i]=n-1-m+i,printf("%d %d\n",L[i],R[i]); 
	fflush(stdout);
	for(int i=1;i<=m;i++){
		do ch=gc(); while(ch!='0'&&ch!='1');
		if(ch=='0') ++d[1],--d[L[i]-1],++d[R[i]+1];
		if(ch=='1') ++d[L[i]],--d[R[i]+1];
	}
	for(int i=1;i<=n;i++) d[i]+=d[i-1];
	for(int i=1;i<=n;i++) if(d[i]==m) printf("%d\n",i);
	return 0;
}