#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e5+5;
int n;
char s[N];
int main(){
	scanf("%d",&n);
	printf("%d\n",n-1);
	for(int i=1;i<n;i++){
		printf("%d %d\n",1,i);
	}
	fflush(stdout);
	scanf("%s",s+1);
	for(int i=1;i<n;i++){
		if(s[i]=='1'){
			printf("%d\n",i);
			fflush(stdout);
			return 0;
		}
	}
	printf("%d\n",n);
	fflush(stdout);
	return 0;
}