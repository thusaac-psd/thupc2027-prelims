# include <bits/stdc++.h>

using namespace std ;

const int MOD = 1e9 + 7 ;
int qmi( int a , int b )
{
	int res = 1 ;
	while ( b )
	{
		if ( b & 1 ) res = 1ll * res * a % MOD ;
		a = 1ll * a * a % MOD ;
		b >>= 1 ;
	}
	return res ;
}
int inv( int x )
{
	return qmi( x , MOD - 2 ) ;
}
int pre[2005] ;
int n , k ;
struct Edge
{
	int to , next ;
} g[4005] ;
int fte[2005] , gsz ;
void addedge( int x , int y )
{
	g[++ gsz] = ( Edge)  { y , fte[x] } ;
	fte[x] = gsz ;
}
int a[2005] ;
typedef long long ll ;
int res = 0 ;
int fa[2005][11] , deep[2005] ;
void dfs( int x , int father )
{
	fa[x][0] = father ;
	for ( int i = 1 ; i <= 10 ; i++ ) fa[x][i] = fa[fa[x][i - 1]][i - 1] ;
	deep[x] = deep[father] + 1 ;
	for ( int i = fte[x] ; i ; i = g[i].next )
	{
		int y = g[i].to ;
		if ( y == father ) continue ;
		dfs( y , x ) ;
	}
}
int gfa( int x , int t )
{
	int y = x ;
	for ( int i = 10 ; i >= 0 ; i-- )
		if ( ( t >> i ) & 1 ) y = fa[y][i] ;
	return y ;
}
int v1[2005] , v2[2005] , iv1[2005] ;
int mul[2005] , imul[2005] ;
int nrt ;
void dfs2( int x )
{
//	printf("rdfs:%d\n" , x) ;
	for ( int i = fte[x] ; i ; i = g[i].next )
	{
		int y = g[i].to ;
		if ( y == fa[x][0] ) continue ;
		v1[x] = 1ll * v1[x] * v2[y] % MOD ;
		iv1[x] = 1ll * iv1[x] * pre[v2[y]] % MOD ;
	}
	if ( deep[x] - deep[nrt] >= k / 2 )
	{
		int tt = gfa( x , deep[x] - k / 2 ) ;
		int now = 1ll * ( v1[x] - 1 ) * mul[fa[x][0]] % MOD ;
		now = 1ll * now * imul[fa[tt][0]] % MOD ;
//		printf("ok:%d %d\n" , tt , now) ;
		res = ( res + now ) % MOD ;
	}
//	if ( deep[x] - deep[nrt] >= k && a[x] - a[nrt] == ( deep[x] - deep[nrt] ) - k )
//	{
//		int t1 = gfa( x , k / 2 ) , t2 = gfa( x , deep[x] - k ) ;
//		int now = 1ll * mul[t1] * inv( mul[fa[t2][0]] ) % MOD ;
//		res = ( res + now ) % MOD ;
//	}
	for ( int i = fte[x] ; i ; i = g[i].next )
	{
		int y = g[i].to ;
		if ( y == fa[x][0] ) continue ;
		int ww = 1ll * v1[x] * pre[v2[y]] % MOD ;//
		mul[x] = 1ll * mul[fa[x][0]] * ww % MOD ;//
		imul[x] = 1ll * imul[fa[x][0]] * iv1[x] % MOD ;
		imul[x] = 1ll * imul[x] * v2[y] % MOD ;
		dfs2( y ) ;
	}
}
void rsolve( int rt )
{
//	printf("rsolve:%d\n" , rt) ;
	nrt = rt ;
	deep[rt] = -1 ;
	dfs( rt , rt ) ;
	for ( int i = 1 ; i <= n ; i++ ) v1[i] = 1 , v2[i] = 1 , iv1[i] = 1 ;
	for ( int i = 1 ; i <= n ; i++ )
	{
		if ( deep[i] < k ) continue ;
		if ( a[i] == a[rt] && i < rt ) continue ;
		int x = gfa( i , k / 2 ) ;
//		printf("%d %d\n" , i , x) ;
		if ( a[i] - a[rt] != deep[i] - k ) continue ;
//		printf("ok:%d %d\n" , i , k / 2 - 1 ) ;
		v2[gfa( i , k / 2 - 1 )]++ ; 
	}
//	for ( int i = 1 ; i <= n ; i++ ) printf("v2:%d %d\n" , i , v2[i]) ;
	mul[rt] = 1 , imul[rt] = 1 ;
	dfs2( rt ) ;
//	printf("res:%d\n" , res) ;
}
int val[2005] ;
void dfs3( int x , int father )
{
	deep[x] = deep[father] + 1 ;
	if ( x != nrt && deep[x] - deep[nrt] == a[x] - a[nrt] ) 
	{
		res = ( res + val[father] ) % MOD ;
		val[x] = ( val[father] + val[father] ) % MOD ;
	}
	else val[x] = val[father] ;
	for ( int i = fte[x] ; i ; i= g[i].next )
	{
		int y = g[i].to ;
		if ( y == father ) continue ;
		dfs3( y , x ) ;
	}
} 
void solve0()
{
	for ( int i = 1 ; i <= n ; i++ )
	{
		deep[i] = -1 ;
		val[i] = 1 ;
		nrt = i ;
		dfs3( i , i ) ;
	}
}
void solve()
{
	scanf("%d%d" , &n , &k) ;
	gsz = 0 ;
	for ( int i = 1 ; i <= n ; i++ ) fte[i] = 0 ;
	for ( int i = 1 ; i < n ; i++ )
	{
		int x , y ;
		scanf("%d%d" , &x , &y) ;
		addedge( x , y ) , addedge( y , x ) ;
	}
	for ( int i = 1 ; i <= n ; i++ ) scanf("%d" , a + i) ;
	res = n ;
//	printf("pre:%d\n" , res) ;
	if ( k > 0 || ( k & 1 ) ) 
	{
		for ( int i = 1 ; i <= n ; i++ )
		{
			deep[i] = -1 ;
			dfs( i , i ) ;
			for ( int j = i + 1 ; j <= n ; j++ )
			{
	//			if ( j == i ) continue ;
	//			printf("now:%d %d %d %d %d %d\n" , i , j , a[i] , a[j] , deep[j] , k) ;
				if ( abs( a[j] - a[i] ) == deep[j] + k ) res = ( res + 1 ) % MOD ;
			}
		}
		printf("%d\n" , res) ;
	}
	else
	{
		k = -k ;
		//要特判k=0
		if ( k == 0 )
			solve0() ;
		//这里k!=0 
		else
		{
			for ( int i = 1 ; i <= n ; i++ )
			{
				rsolve( i ) ;
			}
		}
		printf("%d\n" , ( res + MOD ) % MOD) ;
	}
}

int main()
{
	for ( int i = 1 ; i <= 2000 ; i++ ) pre[i] = qmi( i , MOD - 2 ) ;
	int t ;
	scanf("%d" , &t) ;
	while ( t -- ) solve();
	return 0 ;
}
/*
1
4 -2
1 2
2 3
2 4
0 1 0 0
*/