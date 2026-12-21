#include<bits/stdc++.h>
using namespace std;

#ifdef __unix__
#define gc getchar_unlocked
#else
#define gc _getchar_nolock
#endif
template<typename type>
inline void read(type &x){x=0;int Gflag=0,ch=gc();while(!isdigit(ch))Gflag=ch=='-',ch=gc();while(isdigit(ch))x=(x<<1)+(x<<3)+(ch^48),ch=gc();if(Gflag)x=-x;}
const int MAXN = 2e6 + 87;

int T, n, a[MAXN] = {2000000000};
int root = 1;
vector<int>e[MAXN];
void dfs(int fa, int pa){
	
	if(a[fa] > a[root]){
		
		root = a[fa];
	}
	for(int i = 0; i < e[fa].size(); i++){
		
		if(e[fa][i] != pa)continue;
		dfs(e[fa][i], fa);
	}
}
long long ans;
void dfs2(int fa, int pa){
	
	if(a[fa] > a[pa]){
		
		ans += a[fa] - a[pa];
	}
	for(int i = 0; i < e[fa].size(); i++){
		
		if(e[fa][i] != pa)continue;
		dfs(e[fa][i], fa);
	}
}

signed main(){
	
	read(T);
	
	while(T--){
		
		root = 1;
		ans = 0;
		read(n);
		for(int i = 1; i <= n; i++)read(a[i]), e[i].clear();
		for(int i = 1, u, v; i < n; i++){
			
			read(u);
			read(v);
			e[u].push_back(v);
			e[v].push_back(u);
		}
		dfs(1, 0);
		dfs2(root, 0);
		ans += a[root];
		cout <<"  " << ans << "\n";
	}
	
	return 0;
}
/*
7
1
-3
3
2 -1 2
1 2
2 3
4
0 1 1 1
1 2
1 3
1 4
5
2 -1 0 2 1
1 2
1 3
3 4
3 5
2
-2 3
1 2
4
1000000000 -1000000000 1000000000 -1000000000
1 2
2 3
3 4
4
0 0 0 0
1 2
1 3
1 4
*/