#include<bits/stdc++.h>
using namespace std;
const int N=20;
int n,f[1<<N],g[1<<N];
int pre[1<<N],to[1<<N]; 
queue<int> Q;
void dfs(int i){
	if(f[i])return;
	f[i]=1;
	for(int j=0;j<n;j++){
		int c=i>>j&1;
		int p=j-1;
		for(;p>=0;p--)if((i>>p&1)==c)break;
		int q=j+1;
		for(;q<n;q++)if((i>>q&1)==c)break;
		int s=i^(1<<j);
		if(p>=0)s^=(1<<p);
		if(q<n)s^=(1<<q);
		if(!f[s]){
			pre[s]=j;
			to[s]=i;
			Q.push(s);
		}
	}
}
void dfs2(int i,int j){
	if(j==n){
		g[i]=1;
		return;
	}
	if(j>n)return;
	int c=i>>(j-1)&1;
	dfs2(i^((c^1)<<j),j+1);
	dfs2(i^((c^1)<<j+1)^(c<<j),j+2);
}
bool chk(int i){
	if((i&1)==(i>>1&1))return 1;
	if((i>>(n-1)&1)==(i>>(n-2)&1))return 1;
	for(int j=2;j+1<n;j++){
		if((i>>j&1)==(i>>(j-1)&1)&&(i>>j&1)==(i>>(j+1)&1))return 1;
	}
	return 0;
}
char s[N+3]; 
signed main(){
	scanf("%d",&n);
	Q.push(0);
	while(!Q.empty()){
		int i=Q.front();Q.pop();
		dfs(i);
	}
	int cnt=0; 
	for(int i=0;i<(1<<n);i++)if(!f[i]){
		for(int j=0;j<n;j++)printf("%d",i>>j&1);
		printf(" %d\n",f[i]);
		cnt++;
	} 
	int x=0;
	scanf("%s",s);
	for(int i=0;i<n;i++)x^=(s[i]-'0')<<i;
	printf("%d\n",x); 
	while(x!=0){
		for(int j=0;j<n;j++)printf("%d",x>>j&1);
		printf(" %d\n",pre[x]);
		x=to[x];
	}
	return 0;
	dfs2(1,2);
	dfs2(2,2);
	cnt=0; 
//	for(int i=0;i<(1<<n);i++)if(!g[i]){
//		for(int j=0;j<n;j++)printf("%d",i>>j&1);
//		printf(" %d\n",g[i]);
//		cnt++;
//	}
	for(int i=0;i<(1<<n);i++)if(f[i]!=chk(i)){
		printf("WA:%d %d %d\n",i,f[i],g[i]);
		for(int j=0;j<n;j++)printf("%d",i>>j&1);
		puts(""); 
	} 
	printf("%d\n",cnt);
}