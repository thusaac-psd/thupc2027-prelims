#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
char s[N];
int main() {
	int n; scanf("%d",&n);
	if(n==2) {
		printf("%d\n",1);
		printf("%d %d\n",1,1);
		fflush(stdout);
		scanf("%s",s+1);
		printf("%d\n",s[1]=='1'?1:2);
		return 0;
	}
	int m=(n+1)/2;
	printf("%d\n",m);
	printf("%d %d\n",1,2);
	for(int i=2; i<m; i++) {
		printf("%d %d\n",2*i-2,2*i);
	}
	printf("%d %d\n",2*m-2,2*m-1);
	fflush(stdout);
	scanf("%s",s+1);
	vector<int> pos;
	for(int i=1; i<=m; i++) {
		if(s[i]=='1') pos.push_back(i);
	}
	if(pos.size()==0) printf("%d\n",n);
	else if(pos.size()==1) {
		if(pos[0]==1) printf("%d\n",1);
		else if(pos[0]==2*m-1) printf("%d\n",2*m-1);
		else printf("%d\n",2*pos[0]-1);
	} else {
		printf("%d\n",2*pos[0]);
	}
	fflush(stdout);
	return 0;
}