#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=2000005;
int t,n,fl;
int a[1005],b[1005],ans[100005];
char s[N];
int main(){
	scanf("%d",&t);
	for(int z=1;z<=t;z++){
		for(int i='a';i<='z';i++){
			a[i]=b[i]=0;
		}
		scanf("%s",s+1);
		n=strlen(s+1);
		for(int i=1;i<=n;i++) a[s[i]]++;
		scanf("%s",s+1);
		n=strlen(s+1);
		for(int i=1;i<=n;i++) b[s[i]]++;
		fl=1;
		for(int i='a';i<='z';i++){
			if(abs((a[i]-b[i]))%2) fl=0;
		}
		ans[z]=fl;
	}
	for(int i=1;i<=t;i++) printf("%d",ans[i]);
	return 0;
}
