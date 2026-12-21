#include<bits/stdc++.h>
using namespace std;
int f[30],g[30];
int main(){
	int T;
	scanf("%d\n",&T);
	while(T--){
		string a,b;
		cin>>a>>b;
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		for(int i=0;i<a.size();i++) f[a[i]-'a']++;
		for(int i=0;i<b.size();i++) g[b[i]-'a']++;
		int flag=1;
		for(int i=0;i<26;i++) flag&=(abs(f[i]-g[i]+1)&1);
		printf("%d",flag);
	}
	return 0;
}