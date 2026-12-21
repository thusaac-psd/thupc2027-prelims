#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1e6+5;
int T,n,m,b[26];
char s1[N],s2[N];
int main(){
	// freopen("1.out","w",stdout);
	scanf("%d",&T);
	while(T--){
		scanf("\n%s\n%s",s1+1,s2+1);
		n=strlen(s1+1);
		m=strlen(s2+1);
		memset(b,0,sizeof(b));
		for(int i=1;i<=n;i++){
			b[s1[i]-'a']++;
		}
		for(int i=1;i<=m;i++){
			b[s2[i]-'a']--;
		}
		int flag=0;
		for(int i=0;i<26;i++){
			if(b[i]%2)flag=1;
		}
		if(flag)printf("0");
		else printf("1");
	}
	return 0;
}