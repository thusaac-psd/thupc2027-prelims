#include<bits/stdc++.h>
using namespace std;
int t,n,m,s1[26],s2[26];
char a[1000005],b[1000005];
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%s%s",a+1,b+1);
		n=strlen(a+1);m=strlen(b+1);
		for(int i=0;i<26;i++) s1[i]=0,s2[i]=0;
		for(int i=1;i<=n;i++) s1[a[i]-'a']++;
		for(int i=1;i<=m;i++) s2[b[i]-'a']++;
		int flag=0;
		for(int i=0;i<26;i++){
			int d=abs(s1[i]-s2[i]);
			if(d&1){
				flag=1;break;
			}
		}
		if(flag==1) printf("0");
		else printf("1");
	}
	return 0;
} 