#include<bits/stdc++.h>
using namespace std;
int T,n,m;
char a[1000005],b[1000005];
int c1[35],c2[35];
int main(){
	cin>>T;
	while(T--){
		scanf("%s",a+1);scanf("%s",b+1);
		n=strlen(a+1),m=strlen(b+1);
		memset(c1,0,sizeof c1);memset(c2,0,sizeof c2);
		for(int i=1;i<=n;i++)c1[a[i]-'a']++;
		for(int i=1;i<=m;i++)c2[b[i]-'a']++;
		bool fl=1;
		for(int i=0;i<26;i++){
			if(abs(c1[i]-c2[i])&1)fl=0;
		}
		if(fl)cout<<1;
		else cout<<0;
	}
	return 0;
}