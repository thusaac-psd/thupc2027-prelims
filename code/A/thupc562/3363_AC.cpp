#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
typedef unsigned long long ull; 
const int N=1e6+5,mod=998244353;

int T,num[30],num1[30];
char s[N],t[N];
int ans[N],tot;

int main(){
	scanf("%d",&T);
	while(T--){
		scanf("%s%s",s+1,t+1);
		int n=strlen(s+1),m=strlen(t+1);
		memset(num,0,sizeof(num));
		memset(num1,0,sizeof(num1));
		for(int i=1;i<=n;i++){
			num[s[i]-'a']++;
		}
		for(int i=1;i<=m;i++){
			num1[t[i]-'a']++;
		}
		bool flag=true;
		for(int i=0;i<26;i++){
			if(abs(num1[i]-num[i])&1){
				flag=false;
				break;
			}
		}
		if(flag) ans[++tot]=1;
		else ans[++tot]=0;
	}
	for(int i=1;i<=tot;i++){
		printf("%d",ans[i]);
	}
	puts("");
}