#include<bits/stdc++.h>
using namespace std;

const int N=1e6+5;

char s[N],t[N];

int s1[2][26],s2[2][26];

void work(){
	scanf("%s",s);
	scanf("%s",t);
	int n=strlen(s),m=strlen(t);
	memset(s1[0],0,sizeof(s1[0]));
	memset(s1[1],0,sizeof(s1[1]));
	memset(s2[0],0,sizeof(s2[0]));
	memset(s2[1],0,sizeof(s2[1]));
	for(int i=0;i<n;i++)
		s1[0][s[i]-'a']++;
	for(int i=0;i<m;i++)
		s2[0][t[i]-'a']++;
	bool flag=1;
	for(int i=0;i<26;i++)
		for(int k=0;k<1;k++)
			flag&=((s1[k][i]&1)==(s2[k][i]&1));
	printf("%d",flag);
}

signed main(){
	int T;
	scanf("%d",&T);
	while(T--) work();
	return 0;
}