#include<bits/stdc++.h>
using namespace std;
const int N=100005;
int n,i;
char c[N];
int main()
{
	scanf("%d",&n);
	if(n&1){
		printf("%d\n",n/2+1);
		for(i=1;i<=n/2+1;i++) printf("%d %d\n",i,i+n/2);
		fflush(stdout);
		scanf("%s",c+1);
		if(c[1]=='0'){
			for(i=1;i<=n/2+1;i++) if(c[i]=='1') break;
			printf("%d",i+n/2);
		}
		else{
			for(i=1;i<=n/2+1;i++) if(c[i]=='0') break;
			printf("%d",i-1);
		}
	}
	else{
		printf("%d\n",n/2);
		for(i=1;i<=n/2;i++) printf("%d %d\n",i,i+n/2-1);
		fflush(stdout);
		scanf("%s",c+1);
		if(c[1]=='0'){
			for(i=1;i<=n/2;i++) if(c[i]=='1') break;
			printf("%d",i+n/2-1);
		}
		else{
			for(i=1;i<=n/2;i++) if(c[i]=='0') break;
			printf("%d",i-1);
		}
	}
	fflush(stdout);
	return 0;
}