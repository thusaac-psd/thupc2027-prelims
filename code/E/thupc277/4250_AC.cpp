#include<cstdio>
char c[100005];
int main(){
	int n,m;
	scanf("%d",&n),m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++)printf("%d %d\n",i,i+m-1);
	fflush(stdout);
	scanf("%s",c+1);
	bool fl=1;
	for(int i=1;i<=m;i++)if(c[i]=='0')fl=0;
	if(fl){
		printf("%d\n",m);
		fflush(stdout);
		return 0;
	}
	fl=1;
	for(int i=1;i<=m;i++)if(c[i]=='1')fl=0;
	if(fl){
		printf("%d\n",n);
		fflush(stdout);
		return 0;
	}
	if(c[1]=='1'){
		for(int i=1;i<=m;i++)if(c[i]=='0'){
			printf("%d\n",i-1);
		fflush(stdout);
		return 0;
		}
	}
	else{
		for(int i=m;i;i--)if(c[i]=='0'){
			printf("%d\n",m+i);
		fflush(stdout);
		return 0;
		}
	}
}