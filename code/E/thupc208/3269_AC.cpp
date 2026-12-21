#include <bits/stdc++.h>
using namespace std;
#define N 100050
int n,i,m;
vector<int> l,r;
char s[N];
int main()
{
	scanf("%d",&n);
	l.push_back(1);
	r.push_back((n+1)/2);
	for (i=2;i<=(n+1)/2;i++){
		l.push_back(i);
		r.push_back((n+1)-i);
	}
	m=l.size();
	printf("%d\n",m);
	fflush(stdout);
	for (i=0;i<m;i++) printf("%d %d\n",l[i],r[i]),fflush(stdout);
	scanf("%s",s);
	for (i=1;i<m;i++) if (s[i]=='0') break;
	if (s[0]=='1') printf("%d\n",i),fflush(stdout);
	else printf("%d\n",(n+1)-i),fflush(stdout);
	return 0;
}
