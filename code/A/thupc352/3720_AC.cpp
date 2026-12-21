#include<bits/stdc++.h>
#define N 1000005
#define int long long
#define db double
#define ui unsigned
#define ul unsigned long long
#define mem(x) memset(x,0,sizeof(x))
#define fo(i,l,r) for(int i=(l);i<=(r);i++)
#define rf(i,r,l) for(int i=(r);i>=(l);i--)
using namespace std;
int C,T,n,m,k,lst,ans,op,x,y,z;
int h[26];
char c[N];
int max(int x,int y){return x>y?x:y;}
int min(int x,int y){return x<y?x:y;}
void ckmax(int &x,int y){if(y>x)x=y;}
void ckmin(int &x,int y){if(y<x)x=y;}
int read(){
	int sum=0;bool f=0;char c=getchar();
	for(;c<48||c>57;c=getchar())if(c==45)f=1;
	for(;c>=48&&c<=57;c=getchar())sum=sum*10+(c&15);
	return f?-sum:sum; 
}
signed main(){
	T=read();
	while(T--){
		scanf("%s",c+1);
		n=strlen(c+1);
		fo(i,1,n)h[c[i]-97]^=1;
		scanf("%s",c+1);
		n=strlen(c+1);
		fo(i,1,n)h[c[i]-97]^=1;
		bool f=1;
		fo(i,0,25)if(h[i])f=0;
		printf("%d",f);
		fo(i,0,25)h[i]=0;
	} 
	return 0;
}