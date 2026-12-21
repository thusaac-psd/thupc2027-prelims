#include <bits/stdc++.h>
using namespace std;
char str[100005];
int main(){
	int n; scanf("%d",&n);
	printf("%d\n",n-1);
	for(int i=1;i<n;++i) printf("%d %d\n",i,i);
	fflush(stdout);
	scanf("%s",str+1);
	for(int i=1;i<n;++i) if(str[i]=='1'){
		printf("%d\n",i); return 0;
	}
	printf("%d\n",n);
}