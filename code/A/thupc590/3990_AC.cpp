#include<bits/stdc++.h>
#define int long long
using namespace std;
int rd(){
	int x=0;char ch=getchar();bool f=0;
	while(ch<'0'||ch>'9')f|=ch=='-',ch=getchar();
	do{x=(x<<3)+(x<<1)+(ch^48),ch=getchar();}while(ch>='0'&&ch<='9');
	return f?-x:x;
}
int T=rd(),n,m,ca[26],cb[26];
char a[1000001],b[1000001];
bool tp(){
	for(int i=0;i<26;i++)ca[i]=cb[i]=0;
	for(int i=1;i<=n;i++)ca[a[i]-'a']++;
	for(int i=1;i<=m;i++)cb[b[i]-'a']++;
	for(int i=0;i<26;i++)if(ca[i]%2!=cb[i]%2)return 0;
	return 1;
}
signed main(){
	while(T--){
		scanf("%s%s",a+1,b+1),n=strlen(a+1),m=strlen(b+1);
		if(n%2!=m%2){printf("0");continue;}
		printf(tp()?"1":"0");
	}
	return 0;
}