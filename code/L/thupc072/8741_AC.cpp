#include <bits/stdc++.h>

#define ll long long
#define maxn 2007
#define M 1000000007
 
using namespace std;

ll T , n , K , m , len , a[maxn], vis[maxn] , fa[maxn] , d[maxn]  , st[maxn] , lst[maxn] , f[maxn] , g[maxn] , iv[maxn]; 
vector< int >v[maxn] , e[maxn];

ll fp( ll s1 ,ll s2 )
{
	ll sum = 1;
	while( s2 ) {
		if( s2 % 2 ) sum = sum * s1 % M;
		s1 = s1 * s1 % M; s2 /= 2;
	}
	return sum;
}

void dfs( int k )
{
	st[++len] = k;
	if( m > 0 && m <= len ) {
		lst[k] = st[len - m + 1];
	}
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			fa[v[k][i]] = k; d[v[k][i]] = d[k] + 1; dfs( v[k][i] );
		}
	--len;
}

void dfs2( int k )
{
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			dfs2( v[k][i] ); g[v[k][i]] = 0;
		}
	for( int i = 0 ; i < e[k].size() ; ++i ) g[e[k][i]] ++;
	ll sum = 1 , sum2 = 1;
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			sum = ( sum * ( 1 + g[v[k][i]] ) ) % M;
			sum2 = ( sum2 + g[v[k][i]] ) % M;
		}
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			f[k] = ( f[k] + sum * iv[1 + g[v[k][i]]] % M * f[v[k][i]] ) % M;
		}
	f[k] = ( f[k] + sum - 1 + M ) % M;
}

void dfs3( int k )
{
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			dfs3( v[k][i] ); f[k] = ( f[k] + f[v[k][i]] ) % M;
		}
	if( vis[k] ) f[k] = ( f[k] * 2 + 1 ) % M;
}



int main() 
{
	ios :: sync_with_stdio( false );
	cin.tie( 0 );
	cin >> T; 
	while( T -- ) {
		cin >> n >> K;
		for( int i =1 ; i <= n + 1 ; ++i ) iv[i] = fp( i , M - 2 );
		for( int i = 1 ;i < n ; ++i ) {
			ll s1, s2; cin>> s1 >> s2; 
			v[s1].push_back( s2 ); v[s2].push_back( s1 );
		}
		for( int i =1 ; i <= n ; ++i ) cin >> a[i];
		
		ll ans = n; m = ( -K ) / 2;
		for( int i = 1 ; i <= n ; ++i )  {
			fa[i] = d[i] = 0; dfs( i );
			if( K > 0 || K % 2 == 1 ) {
				for( int j = i + 1 ; j <= n ; ++j )
					if( j != i && max( a[i] - a[j] , a[j] - a[i] ) == d[j] + K )
						ans ++;
			}else {
				for( int j = 1 ; j <= n ; ++j )
					if( j != i && max( a[i] - a[j] , a[j] - a[i] ) == d[j] + K && ( a[i] == a[j] && j > i || a[j] > a[i] ) ) {
						vis[j] = 1; //cout << i << " " << j << "\n"; 
						if( fa[lst[j]] ) e[fa[lst[j]]].push_back( lst[j] );
						else if( K != 0 )ans ++;
					}else vis[j] = 0;
				if( K != 0 ) {
					dfs2( i );
				}else {
					dfs3( i );
				}
				ans = ( ans + f[i] ) % M;
				for( int j = 1;  j <= n ; ++j ) {
					vis[j] = 0; lst[j] = 0; f[j] = 0; e[j].clear();
				} 
			}
		}
		cout << ans << "\n";
		for( int i =1; i <= n ; ++i ) v[i].clear();
	}
    return 0;
}
