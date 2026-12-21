#include<bits/stdc++.h>
#include<cassert>
#define cmin(a,b) a=std::min(a,b)
#define cmax(a,b) a=std::max(a,b)
#define inf ((int)1e18)
#define mod
#define maxn 1000006
#define int long long
#define pb push_back
#define popc __builtin_popcountll
#define pii std::pair<int,int>
#define arr(x) std::array<int,x>
#define fi first
#define se second
bool Mst;
int n,tot;
int sum[maxn];
char ret[maxn];
bool Med;
signed main(){
	fprintf(stderr,"used: %lld MB\n" ,(&Med-&Mst)/1024/1024);
	scanf("%lld",&n);
	printf("%lld\n",tot=(n+1)/2);
	for(int i=1;i<=tot;i++){
		printf("%lld %lld\n",i,i+(n-1)/2);
	}
	fflush(stdout);
	scanf("%s",ret+1);
	int mn=inf,mx=-inf;
	for(int i=1;i<=tot;i++){
		int l=i,r=i+(n-1)/2;
		if(ret[i]=='1'){
			sum[1]++,sum[l]--,sum[r+1]++;
		}else{
			sum[l]++,sum[r+1]--;
		}
	}
	int p=0;
	for(int i=1;i<=n;i++){
		sum[i]+=sum[i-1];
		if(!sum[i]) p=i;
	}
	printf("%lld\n",p);
	return 0;
}
