#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define int long long
const int N=2e6+10;
int T;
int n;
int a[N]; 
vector <int> G[N];
ll dp[N];//处理完子树 
ll val[N];
bool check(int a,int b){
	if (a<0&&b>0) return 1;
	if (a>0&&b<0) return 1;
	return 0;  
}
void dfs(int x,int last){
	ll maxv=0;
	val[x]=a[x];
	bool flag=0;
	for (int to:G[x]){
		if (to==last) continue;
		dfs(to,x);
		if (check(a[x],val[to])){
			dp[x]+=abs(val[to])+dp[to];
		}
		else{
			maxv=max(maxv,(ll)abs(val[to]));
			flag=1;
			dp[x]+=dp[to]; 
		}
	}
	if (flag){
		if (maxv<=abs(a[x])){
			if (val[x]>0) val[x]-=maxv;
			else val[x]+=maxv;
			dp[x]+=maxv;
		}
		else{
			ll sum=0;
			for (int to:G[x]){
				if (to==last) continue;
				if (val[to]>0) sum+=max(0ll,val[to]-a[x]);
				else sum+=max(0ll,a[x]-val[to]);
			}
			if (sum+abs(a[x])>maxv){
				if (a[x]>0) val[x]=a[x]-maxv;
				else val[x]=maxv-a[x];
				dp[x]+=maxv;
			}
			else{
				
				val[x]=0;
				dp[x]+=sum+abs(a[x]); 
			}
			
		}
	}
	//cout << x << ' ' << dp[x] << ' ' << val[x] << endl; 
}
signed main(){
	cin.tie(0);
	cout.tie(0);
	ios::sync_with_stdio(0);
	cin >> T;
	while(T--){
		cin >> n;
		for (int i=1;i<=n;i++) G[i].clear(); 
		for (int i=1;i<=n;i++){
			dp[i]=0;
			val[i]=0;
		} 
		for (int i=1;i<=n;i++){
			cin >> a[i];
		}		
		for (int i=1,u,v;i<n;i++){
			cin >> u >> v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		dfs(1,0);
		cout << dp[1]+abs(val[1]) << '\n';
	}


	return 0;
}
/*
1
5
2 -1 0 2 1
1 2
1 3
3 4
3 5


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

1
2
1 2
1 2
*/
