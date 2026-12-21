#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+5;
int n,m;
char s[N];
int main(){
	scanf("%d",&n);
	m=(n+1)/2;
	printf("%d\n",m);
	for(int i=1;i<=m;i++){
		printf("%d %d\n",i,i+m-1);
	}
	fflush(stdout);
	scanf("\n%s",s+1);
	if(s[1]=='1'){
		for(int i=1;i<=m;i++){
			if(s[i]=='0'){
				printf("%d\n",i-1);
				fflush(stdout);
				return 0;
			}
		}
		printf("%d\n",m);
		fflush(stdout);
	}
	else{
		for(int i=1;i<=m;i++){
			if(s[i]=='1'){
				printf("%d\n",m+i-1);
				fflush(stdout);
				return 0;
			}
		}
		printf("%d\n",n);
		fflush(stdout);
	}
	return 0;
}