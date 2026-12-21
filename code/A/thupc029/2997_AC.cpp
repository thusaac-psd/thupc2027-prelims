#include<bits/stdc++.h>
using namespace std;
char s[1000005],t[1000005];
int main()
{
	int tim;cin>>tim;
	while(tim--)
	{
		scanf("%s%s",s+1,t+1);
		int v[26],ans=1;
		for(int i=0;i<26;i++) v[i]=0;
		int n=strlen(s+1);
		int m=strlen(t+1);
		for(int i=1;i<=n;i++) v[s[i]-'a']++;
		for(int i=1;i<=m;i++) v[t[i]-'a']++;
		for(int i=0;i<26;i++) if(v[i]&1) ans=0;
		printf("%d",ans);
	}
	return 0;
}