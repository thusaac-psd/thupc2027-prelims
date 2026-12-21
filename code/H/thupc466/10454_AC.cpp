#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXN = 2e6 + 5;
int T,n;
vector<int> G[MAXN];
int a[MAXN];

struct Slope{
	ll beg1,beg2;
	Slope(){}
	Slope(ll beg1,ll beg2):beg1(beg1),beg2(beg2){}
	void trim(ll p){
		beg1 = max(beg1,p - 1);
		beg2 = max(beg2,p - 1);
	}
};
Slope dp[MAXN];

inline Slope operator + (Slope a,Slope b){
	ll srt[4] = {a.beg1,a.beg2,b.beg1,b.beg2};
	sort(srt,srt + 4);
	return Slope(srt[3],srt[2]);
}

void dfs(int x,int fa){
	dp[x].beg1 = dp[x].beg2 = 0xc0c0c0c0c0c0c0c0;
	for (auto y : G[x]){
		if (y == fa)continue;
		dfs(y,x);
		dp[x] = dp[x] + dp[y];
	}
	dp[x].trim(max(-a[x],0));
	if (a[x] >= a[fa])dp[x].beg1 += a[x] - a[fa];
	else dp[x].beg2 += a[x] - a[fa];
	// printf("dp %d beg1 %lld beg2 %lld\n",x,dp[x].beg1,dp[x].beg2);
}

void cleanup(){
	for (int i = 1;i <= n;i ++)G[i].clear();
}

int main(){
	scanf("%d",&T);
	while (T --){
		scanf("%d",&n);
		for (int i = 1;i <= n;i ++)scanf("%d",a + i);
		for (int i = 1;i < n;i ++){
			int x,y;
			scanf("%d%d",&x,&y);
			G[x].push_back(y);
			G[y].push_back(x);
		}
		dfs(1,0);
		printf("%lld\n",max(dp[1].beg1 + 1,0ll) + max(dp[1].beg2 + 1,0ll));
		cleanup();
	}
	return 0;
}