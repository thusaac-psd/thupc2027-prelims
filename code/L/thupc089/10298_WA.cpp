#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
typedef long double ld;
typedef pair<int, int> PII;
#define int i64
const int N = 2010; const i64 md = 1e9 + 7;
int t, n, k; i64 a [ N ];
vector < int > g [ N ];
int dep [ N ], fa [ N ][ 12 ]; i64 ans;
i64 C2 ( i64 x ) { if ( x < 2 ) return 0; return x * ( x - 1 ) / 2 % md; }
i64 C3 ( i64 x ) { if ( x < 3 ) return 0; return x * ( x - 1 ) % md * ( x - 2 ) % md * ( md + 1 ) / 2 % md * ( md + 1 ) / 3 % md; }
void dfs0 ( int u, int p ) {
	fa [ u ][ 0 ] = p, dep [ u ] = dep [ p ] + 1;
	for ( auto v : g [ u ] ) if ( v != p ) dfs0 ( v, u );
}
int getlca ( int u, int v ) {
	if ( dep [ u ] < dep [ v ] ) swap ( u, v );
	for ( int k = 11; ~k; --k ) {
		if ( dep [ u ] - ( 1 << k ) >= dep [ v ] ) u = fa [ u ][ k ];
	} if ( u == v ) return u;
	for ( int k = 11; ~k; --k ) {
		if ( fa [ u ][ k ] != fa [ v ][ k ] ) u = fa [ u ][ k ], v = fa [ v ][ k ];
	} return fa [ u ][ 0 ];
}
int getdis ( int u, int v ) { return dep [ u ] + dep [ v ] - 2 * dep [ getlca ( u, v ) ]; }
vector < int > chains;
int qpw ( int x, int k ) {
	int res = 1;
	while ( k ) {
		if ( k & 1 ) res = 1ll * res * x % md;
		x = 1ll * x * x % md, k >>= 1;
	} return res;
}
void dfs1 ( int u, int p, int req ) {
	if ( a [ u ] == req ) ans = ( ans + qpw ( 2, chains . size ( ) ) - chains . size ( ) - 1 ) % md;
	if ( a [ u ] == req ) chains . emplace_back ( u );
	for ( auto v : g [ u ] ) if ( v != p ) dfs1 ( v, u, req + 1 );
	if ( a [ u ] == req ) chains . pop_back ( );
}

map < i64, i64 > mp1, mp2, cnt;
void dfs2 ( int u, int p, int dis, int d ) {
	if ( dis == d ) { cnt [ a [ u ] ]++; return; }
	for ( auto v : g [ u ] ) {
		if ( v != p ) dfs2 ( v, u, dis + 1, d );
	}
}
signed main ( ) {
	for ( cin >> t; t; --t ) {
		cin >> n >> k; ans = 0;
		for ( int i = 1; i <= n; ++i ) g [ i ] . clear ( );
		for ( int i = 1; i < n ; ++i ) {
			int u, v; cin >> u >> v;
			g [ u ] . emplace_back ( v );
			g [ v ] . emplace_back ( u );
		} dep [ 0 ] = 0, dfs0 ( 1, 0 );
		for ( int k = 1; k < 12; ++k ) for ( int i = 1; i <= n; ++i ) {
			fa [ i ][ k ] = fa [ fa [ i ][ k - 1 ] ][ k - 1 ];
		}
		for ( int i = 1; i <= n; ++i ) cin >> a [ i ];
		ans = n;
		for ( int i = 1; i <= n; ++i ) for ( int j = i + 1; j <= n; ++j ) {
			if ( getdis ( i, j ) + k == labs ( a [ i ] - a [ j ] ) ) ans = ( ans + 1 ) % md;
		}
		if ( k == 0 ) {
			for ( int i = 1; i <= n; ++i ) dfs1 ( i, 0, a [ i ] );
		} else if ( k < 0 && k % 2 == 0 ) {
			int d = -k / 2; 
			for ( int x = 1; x <= n; ++x ) {
				mp1 . clear ( ), mp2 . clear ( ); 
				int res = ans;
				for ( auto v : g [ x ] ) {
					cnt . clear ( ); 
					dfs2 ( v, x, 1, d ); //!!
					for ( auto ele : cnt ) if ( mp2 . count ( ele . first ) ) {
						ans = ( ans + ele . second * mp2 [ ele . first ] % md ) % md;
					} for ( auto ele : cnt ) if ( mp1 . count ( ele . first ) ) {
						mp2 [ ele . first ] = ( mp2 [ ele . first ] + ele . second * ( mp2 [ ele . first ] + mp1 [ ele . first ] % md ) % md ) % md;
					} for ( auto ele : cnt ) ( mp1 [ ele . first ] += ele . second ) %= md;
				}
			}
		} cout << ans << '\n';
	}
	return 0;
}