#include <iostream>
using namespace std;

int main() {
    // Your code here
    return 0;
}
#include <bits/stdc++.h>
#define pii pair <int , int>
#define pb push_back
#define fi first
#define se second
#define fastio std::ios::sync_with_stdio(false) , std::cin.tie(0) , std::cout.tie(0);
using u32 = unsigned int;
using i64 = long long;
using u64 = unsigned long long;
using namespace std;

const int MAXN = 2e6 + 10;
int TCNT , n;
int val[MAXN];
i64 cnt1[MAXN] , cnt2[MAXN]; // 加次数与减次数

vector <int> a[MAXN];

void dfs(int now , int fapos){
	for(int i : a[now]){
		if(i == fapos) continue;
		dfs(i , now);
	}

	if(a[now].size() == 1 && fapos){
		cnt1[now] = max(0 , -val[now]);
		cnt2[now] = max(0 , val[now]);
		return;
	}

	i64 maxval = max(0 , val[now]) , secmax = max(0 , val[now]);
	for(int i : a[now]){
		if(i == fapos) continue;

		secmax = max(secmax , cnt1[i] + val[now]);
		if(maxval < secmax) swap(maxval , secmax);
		secmax = max(secmax , cnt2[i]);
		if(maxval < secmax) swap(maxval , secmax);
	}

	if(val[fapos] >= val[now]){
		cnt1[now] = maxval - val[now];
		cnt2[now] = secmax;
	}
	else{
		cnt1[now] = secmax - val[now];
		cnt2[now] = maxval;
	}

	if(!fapos) cout << maxval + secmax - val[now] << '\n';
	return;
}

void solve(){
	cin >> n;
	for(int i = 1 ; i <= n ; i++) a[i].clear() , cnt1[i] = cnt2[i] = 0;
	for(int i = 1 ; i <= n ; i++) cin >> val[i];
	for(int i = 1 ; i <= n - 1 ; i++){
		int u , v;
		cin >> u >> v;
		a[u].pb(v) , a[v].pb(u);
	}

	dfs(1 , 0);
	return;
}

int main(){
	fastio;
	cin >> TCNT;
	while(TCNT--) solve();
	return 0;
}
/*
考虑差分，选择的点的性质是是最浅点与其它点方向不同，其它点只与最浅点构成祖先关系且构成封闭
感觉不太好做？选点的限制不太好刻画。考虑树形 DP？
是不是能做，哦我怎么又不会了
是不是，贪啊？
*/