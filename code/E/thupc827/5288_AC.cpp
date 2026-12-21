#include <bits/stdc++.h>
using namespace std;
const int N=1e5+5;
char str[N];
int l[N],r[N];
int main(){
	int n,m; scanf("%d",&n);
	m=(n+1)>>1;
	printf("%d\n",m);
	for(int i=1;i<=m;++i) printf("%d %d\n",i+1,min(i+m,n)),l[i]=i+1,r[i]=min(i+m,n);
	fflush(stdout);
	scanf("%s",str+1);
	for(int i=1;i<m;++i) if(str[i]=='1'&&str[i+1]=='0'){
		cout<<l[i]<<endl; return 0;
	}
	for(int i=1;i<m;++i) if(str[i]=='0'&&str[i+1]=='1'){
		cout<<r[i+1]<<endl; return 0;
	}
	cout<<(str[1]=='1'?r[1]:1)<<endl;
}