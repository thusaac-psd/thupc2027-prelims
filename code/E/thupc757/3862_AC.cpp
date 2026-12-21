#include<bits/stdc++.h>
using namespace std;
char s[100010];
int n;
int main(){
	scanf("%d",&n);
	int m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++) printf("%d %d\n",i,i+m-1);
	fflush(stdout);
	scanf("%s",s+1);
	int a=0,b=0;
	while(s[a+1]=='1') a++;
	while(s[b+1]=='0') b++;
	if(a==m) printf("%d\n",m);
	else if(a!=0) printf("%d\n",a);
	else printf("%d\n",m+b);
	return 0;
}