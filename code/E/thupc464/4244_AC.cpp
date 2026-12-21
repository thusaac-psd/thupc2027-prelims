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
	else{
		bool f=0,f2=1;
		for(int i=1;i<=(n+1)/2;i++) scanf("%1d",&a[i]),f=f||a[i],f2=f2&&a[i]; 
		if(f2) printf("%d\n",(n+1)/2);
		else if(!f) printf("%d\n",n);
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
