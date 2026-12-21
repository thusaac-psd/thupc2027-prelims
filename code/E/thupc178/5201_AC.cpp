#include<bits/stdc++.h>
using namespace std;
int n,m,p=1;char s[100005];
int main(){
	scanf("%d",&n),printf("%d\n",m=n+1>>1);
	for(int i=1;i<=m;printf("%d %d\n",i,min(m+i-1,n)),i++);
	fflush(stdout),scanf("%s",s+1);for(int i=1;i<=m;i++)
		if(s[i]^48) p=max(p,i);else p=p<i?p:m+i;printf("%d",p);
	return 0;
}