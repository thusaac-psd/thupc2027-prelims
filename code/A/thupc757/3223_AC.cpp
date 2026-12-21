#include<bits/stdc++.h>
using namespace std;
char a[1000010],b[1000010];
int cnt[100];
int t,n,m;
int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%s%s",a+1,b+1);
		n=strlen(a+1);
		m=strlen(b+1);
		for(int i=1;i<=n;i++) cnt[a[i]-'a']++;
		for(int i=1;i<=m;i++) cnt[b[i]-'a']++;
		int flg=1;
		for(int i=0;i<26;i++){
			if(cnt[i]%2==1) flg=0;
		}
		if(flg==1) printf("1");
		else printf("0");
		for(int i=0;i<26;i++) cnt[i]=0;
	}
	printf("\n");
	return 0;
}