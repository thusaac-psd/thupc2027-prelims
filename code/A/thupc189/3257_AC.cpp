#include<bits/stdc++.h>
using namespace std;

int T;
int cnt[300];
char s[1000010],t[1000010];

int main()
{
	// freopen("1.in","r",stdin);

	scanf("%d",&T);
	while(T--){
		scanf("%s",s+1);
		scanf("%s",t+1);
		int n=strlen(s+1),m=strlen(t+1);
		for(int i='a';i<='z';++i) cnt[i]=0;
		for(int i=1;i<=n;++i) cnt[s[i]]^=1;
		for(int i=1;i<=m;++i) cnt[t[i]]^=1;
		int flag=1;
		for(int i='a';i<='z';++i) if(cnt[i]) flag=0;
		printf("%d",flag);
	}

	return 0;
}