#include<bits/stdc++.h>
using namespace std ;

typedef long long LL ;
const int N = 2100 , mod = 1e9+7 ;

int n , K , a[N] , dis[N][N] ;
vector<int> E[N] ;
int rt ; 
void get( int x , int fa )
{
	for(int t : E[x] ) {
		if( t == fa ) continue ;
		dis[rt][t] = dis[rt][x] + 1 ;
		get(t,x) ;
	}
}
LL ans , pw[N] ;
void dfs1( int x , int fa , int val )
{
	if( a[rt]<a[x] || (a[rt]==a[x]&&rt<x) ) {
		if( a[x]-a[rt]==dis[x][rt] ) {
			ans += pw[val] ;
			ans %= mod ;
			val ++ ;
		} 
	}
	for(int t : E[x] ) {
		if( t == fa ) continue ;
		dfs1(t,x,val) ;
	}
}
int stk[N] , top ;
vector<int> ve[N] ;
int FF[N] ;
void dfs( int x , int fa )
{
	if( top >= K ) ve[stk[top+1-K]].push_back(x) ;
	if( top+2-K>=1 ) FF[x] = stk[top+2-K] ;
	if( K == 1 ) FF[x] = x ;
	stk[++top] = x ;
	for(int t : E[x] ) {
		if( t == fa ) continue ;
		dfs(t,x) ;
	}
	top -- ;
}
int kk ;
LL ksm( LL a , LL b )
{
	LL res = 1 , t = a % mod ;
	while( b ) {
		if( b&1 ) res = res * t % mod ;
		b = b >> 1 ;
		t = t * t % mod ;
	}
	return res ;
}
LL iv[N] ;
void dfs2( int x , int fa , LL val )
{
	LL sum = 1 ;
	unordered_map<int,int> s ;
	for(int y : ve[x] ) {
//		printf("  %d " , y ) ;
		if( a[y]>a[rt]||(a[y]==a[rt]&&y>rt) ) {
			if( a[y]-a[rt]==dis[y][rt]+kk ) {
				if( FF[y] ) s[FF[y]] ++ ;
			}
		}
	}
	for(auto R : s ) {
		sum = sum * (R.second+1) % mod ;
	}
//	printf("%d %d %d\n" , x , val , num ) ;
	if( sum >= 1 ) {
		ans = ( ans + (sum-1)*val ) % mod ;
	}
	for(int t : E[x] ) {
		if( t == fa ) continue ;
		dfs2(t,x,val*sum%mod*iv[s[t]+1]%mod ) ;
	}
}

void solve()
{
	scanf("%d%d" , &n , &K ) ;
	for(int i = 1 ; i <= n ; i ++ ) E[i].clear() , iv[i] = ksm(i,mod-2) ;
	ans = 0 ;
	kk = K ;
	int x , y ;
	for(int i = 1 ; i < n ; i ++ ) {
		scanf("%d%d" , &x , &y ) ;
		E[x].push_back(y) ;
		E[y].push_back(x) ;
	}
	pw[0] = 1 ;
	for(int i = 1 ; i <= n ; i ++ ) {
		pw[i] = pw[i-1]*2%mod ;
		scanf("%d" , &a[i] ) ; 
		rt = i ;
		dis[rt][rt] = 0 ;
		get(rt,0) ; 
	}
	if( K>0 || (K&1) ) {
		int cnt = 0 ;
		for(int i = 1 ; i <= n ; i ++ ) {
			for(int j = i+1 ; j <= n ; j ++ ) {
				if( abs(a[i]-a[j])==dis[i][j]+K ) cnt ++ ;
			}
		}
		printf("%d\n" , (n+cnt)%mod ) ;
		return ;
	}
	if( K == 0 ) {
		for(int i = 1 ; i <= n ; i ++ ) {
			rt = i ;
			dfs1(rt,0,0) ;
		}
		printf("%lld\n" , (ans+n)%mod ) ;
		return ;
	}
	K = (-K)/2 ;//dis = K 
	for(int i = 1 ; i <= n ; i ++ ) {
		rt = i ; 
		top = 0 ;
		dfs(i,0) ;
//		printf("RT = %d\n" , i ) ;
		dfs2(i,0,1) ;
		for(int j = 1 ; j <= n ; j ++ ) {
			ve[j].clear() ; FF[j] = 0 ;
		}
	}
	printf("%lld\n" , (ans+n)%mod ) ;
}
 
int main()
{
//	freopen("data.in","r",stdin) ;
//	freopen("data.out","w",stdout) ;
	int t ;
	scanf("%d" , &t ) ;
	while( t -- ) solve() ;
	return 0 ;
}