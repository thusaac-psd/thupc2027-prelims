#include<bits/stdc++.h>
#define F5 fflush(stdout)
using namespace std;
const int N=100005;
int n,k,m; 
char ch[N]; 
int main(){
	scanf("%d",&n);
	k=(n+1)/2;
	m=n-k+1;
	if(n%2==0) m--;
	printf("%d\n",m);
	for(int i=1;i<=m;i++) printf("%d %d\n",i,i+k-1);
	F5;
	scanf("%s",ch+1);
	if(ch[1]=='0'&&ch[m]=='0'){
		printf("%d\n",n);
	}else if(ch[1]=='1'&&ch[m]=='1'){
		printf("%d\n",1+k-1);
	}else if(ch[1]=='1'){
		int p=1;
		while(p+1<=m&&ch[p+1]=='1') p++;
		printf("%d\n",p);
	}else{
		int p=m;
		while(p-1>=1&&ch[p-1]=='1') p--;
		printf("%d\n",p+k-1);
	}
}