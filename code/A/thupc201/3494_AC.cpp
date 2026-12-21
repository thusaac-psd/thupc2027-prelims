#include<bits/stdc++.h>
#include<cassert>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf
#define mod
#define maxn 2000006
#define int long long
#define pb push_back
#define popc __builtin_popcountll
#define pii std::pair<int,int>
#define arr(x) std::array<int,x>
#define fi first
#define se second
bool Mst;
int T;
char A[maxn],B[maxn];
int n,m;
int buk[100];
void prts(){
	scanf("%s%s",A+1,B+1);
	n=strlen(A+1),m=strlen(B+1);
	for(int i=1;i<=n;i++){
		buk[A[i]-'a'+1]++;
	}
	for(int i=1;i<=m;i++){
		buk[B[i]-'a'+1]++;
	}
	int ok=1;
	for(int i=1;i<=26;i++){
		if(((buk[i]%2)+2)%2==1) ok=0;
		buk[i]=0;
	}
	putchar(ok+'0');
}
bool Med;
signed main(){
	// fprintf(stderr,"used: %lld MB\n" ,(&Med-&Mst)/1024/1024);
	scanf("%lld",&T);
	while(T--) prts();
	return 0;
}
