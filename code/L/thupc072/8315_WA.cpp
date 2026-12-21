#include <bits/stdc++.h>

#define ll long long
#define maxn 2007
#define M 1000000007
 
using namespace std;

ll T , n , K , m , len , a[maxn], vis[maxn] , fa[maxn] , d[maxn]  , st[maxn] , lst[maxn] , f[maxn]; 
vector< int >v[maxn] , e[maxn];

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
	ll sum = 1 , sum2 = 1 , o = 0;
	for( int i = 0 ; i < e[k].size() ; ++i ) f[e[k][i]] = ( f[e[k][i]] + 1 ) % M;
	for( int i = 0 ; i < v[k].size() ; ++i )
		if( v[k][i] != fa[k] ) {
			dfs2( v[k][i] ); o = ( o + f[v[k][i]] ) % M;
			sum = sum * ( 1 + f[v[k][i]] ) % M; sum2 = ( sum2 + f[v[k][i]] ) % M;
		}
	f[k] = ( sum - sum2 + vis[k] + o + M ) % M;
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
						if( lst[j] ) e[fa[lst[j]]].push_back( lst[j] );
					}else vis[j] = 0;
				if( K != 0 ) {
					dfs2( i );
				}else {
					dfs3( i );
				}
				ans = ( ans + f[i] ) % M;
		//		cout << f[i] << "\n";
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
