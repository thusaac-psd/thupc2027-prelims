#include <bits/stdc++.h>
using namespace std;
int n;
int a[100005];
int main(){
	scanf("%d",&n);
	if(n==1){
		printf("0\n");
		goto F;
	}
	printf("%d\n",(n+1)/2);
	for(int i=1;i<=(n+1)/2;i++) printf("%d %d\n",i,i+n/2-1);F:;
	fflush(stdout);
	if(n==1) printf("1\n");
	else if(n==2){
		for(int i=1;i<=(n+1)/2;i++) scanf("%1d",&a[i]);
		if(a[1]==1) printf("1\n");
		else printf("2\n");
	}
	else{
		bool f=0;
		for(int i=1;i<=(n+1)/2;i++) scanf("%1d",&a[i]),f=f||a[i]; 
		if(!f) printf("%d\n",n);
		else{
			if(a[1]==1){
				for(int i=1;i<=(n+1)/2;i++) if(a[i]==0){
					printf("%d\n",i-1);
					return 0;
				}
			}else{
				for(int i=(n+1)/2;i>=1;i--) if(a[i]==0){
					printf("%d\n",n-(n+1)/2+i);
					return 0;
				}
			}
		}
	}
	fflush(stdout);
	return 0;
}
