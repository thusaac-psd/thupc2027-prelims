#include <bits/stdc++.h>

#define ll long long
#define maxn 2000007
 
using namespace std;

ll T , n , a[maxn] , p[maxn] , f[maxn] , fa[maxn] , g[maxn] , h[maxn]; 
vector< int >v[maxn];

void dfs( int k )
{
	f[k] = p[k];
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			fa[v[k][i]] = k; dfs( v[k][i] );
			f[k] = max( f[k] , f[v[k][i]] + max( (ll)0 ,a[k] - a[v[k][i]] ) );
		}
}

void dfs2( int k )
{
	g[k] = max( g[k] , p[k] );
	ll sum = g[k];
	for( int i = 0 ; i< v[k].size() ; ++i ) {
		if( v[k][i] != fa[k] ) {
			g[v[k][i]] = max( g[v[k][i]] , sum );
			sum = max( sum , f[v[k][i]] + max( (ll)0 , a[k] - a[v[k][i]] )  );
		}
	}
	sum = g[k];
	for( int i = (int)v[k].size() - 1 ;i >= 0 ; --i ) {
		if( v[k][i] != fa[k] ) {
			g[v[k][i]] = max( g[v[k][i]] , sum );
			sum = max( sum , f[v[k][i]] + max( (ll)0 , a[k] -  a[v[k][i]] )  );
		}
	}
	for( int i = 0 ; i< v[k].size() ; ++i ) {
		if( v[k][i] != fa[k] ) {
			h[v[k][i]] = g[v[k][i]]; g[v[k][i]] += max( (ll)0 ,a[v[k][i]] - a[k] );
			dfs2( v[k][i] ); 
		}
	}
}

ll get( ll s1 , ll s2 ,ll s3 )
{
	if( s3 < 0 ) return 2000000000000000000;
	//cout << s1 << " " << s2 << " " << s3 << "\n"; 
	s1 = max( s1 , s2 );
	s2 = max( s2 , s1 - s3 );
	return s1 + s2;
}

int main() 
{
	ios :: sync_with_stdio( false );
	cin.tie( 0 );
	cin >> T; 
	while( T -- ) {
		cin >> n;
		for( int i =1 ; i <= n ; ++i ) cin >> a[i];
		for( int i = 1 ;i < n ; ++i ) {
			ll s1, s2; cin>> s1 >> s2; 
			v[s1].push_back( s2 ); v[s2].push_back( s1 );
		}
		for( int i = 1 ; i <= n ; ++i ) p[i] = max( a[i] , (ll)0 );
		dfs( 1 ); dfs2( 1 );
		ll ans = 2000000000000000000;
	//	for( int i =1 ; i <= n ; ++i ) cout << g[i] << " "; 
		for( int i =1 ; i<= n ; ++i ) ans = min( ans , 2 * max( f[i] , g[i] ) - a[i] );
		for( int i = 2 ; i <= n ; ++i ) 
			ans = min( ans , min( get( f[i] , h[i] , a[i] - a[fa[i]] ) - a[fa[i]] 
			, get( h[i] , f[i] , a[fa[i]] - a[i] ) - a[i] ) );
		cout << ans << "\n";
		for( int i =1; i <= n ; ++i ) v[i].clear();
		for( int i = 1 ; i <= n ; ++i ) f[i] = g[i] = fa[i] = 0;
	}
    return 0;
}
