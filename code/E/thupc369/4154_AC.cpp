#include<cstdio>
const int N=1e5+5;
int a[N];
int main(){
	int n;
	scanf("%d",&n);
	printf("%d\n",(n+1)/2);
	for(int i=1;i<=(n+1)/2;i++) printf("%d %d\n",i,i+(n/2)-1);
	fflush(stdout);
	for(int i=1;i<=(n+1)/2;i++) scanf("%1d",&a[i]);
	if(!a[1]){
		for(int i=1;i<=(n+1)/2;i++){
			if(a[i]){
				printf("%d\n",i+(n/2)-1);
				return 0;
			}
		}
		printf("%d\n",n);
		return 0;
	}
	for(int i=1;i<=(n+1)/2;i++){
		if(!a[i]){
			printf("%d\n",i-1);
			return 0;
		}
	}
	printf("%d\n",n/2);
	return 0;
	
}