#include <bits/stdc++.h>
using namespace std;

const int maxn=1e6+7;
int t,n,m;
int sa[maxn],sb[maxn];
char a[maxn],b[maxn];

int main(){
	scanf("%d",&t);
	while(t--){
		scanf("%s%s",a+1,b+1);
		n=strlen(a+1),m=strlen(b+1);
		for(int i='a';i<='z';i++) sa[i]=sb[i]=0;
		for(int i=1;i<=n;i++) sa[a[i]]++;
		for(int i=1;i<=m;i++) sb[b[i]]++;
		bool flag=1;
		for(int i='a';i<='z';i++) if(sa[i]%2!=sb[i]%2) flag=0;
		if(flag) putchar('1');
		else putchar('0');
	}
	return 0;
}