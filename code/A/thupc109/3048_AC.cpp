#include<bits/stdc++.h>
using namespace std;
int t,n,m,b[30];
char s1[1000005],s2[1000005];
int main(){
	cin>>t;
	while(t--){
		scanf("%s%s",s1+1,s2+1);
		n=strlen(s1+1),m=strlen(s2+1);
		memset(b,0,sizeof(b));
		for(int i=1;i<=n;i++){
			b[s1[i]-'a']^=1;
		}
		for(int i=1;i<=m;i++){
			b[s2[i]-'a']^=1;
		}
		bool ok=1;
		for(int i=0;i<26;i++){
			if(b[i]){
				ok=0;
				break;
			}
		}
		if(ok) putchar('1');
		else putchar('0');
	}
	return 0;
}