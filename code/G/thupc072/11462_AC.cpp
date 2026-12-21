#include <bits/stdc++.h>

#define ll long long
#define maxn 1000007
using namespace std;

ll n , m , s , K , ans , x[maxn] , y[maxn] , w[maxn] , fa[maxn] , vis[maxn] , vis2[maxn] , b[maxn];
ll pos[maxn]; vector< int >v[maxn], v2[maxn];

void dfs( int k )
{
	if( vis[k] ) return ;
	vis[k] = 1;
	for( int i = 0 ; i < v[k].size() ; ++i ) dfs( v[k][i] );
}


void dfs2( int k )
{
	if( vis2[k] ) return ;
	vis2[k] = 1;
	for( int i = 0 ; i < v2[k].size() ; ++i ) dfs2( v2[k][i] );
}

bool cmp( ll s1 ,ll s2 )
{
	return w[s1] > w[s2];
}

ll find( ll k )
{
	if( fa[k] == k ) return k;
	return fa[k] = find( fa[k] );
}

int main() 
{
	ios :: sync_with_stdio( false );
	cin.tie( 0 );
	cin >> n >> m;
	for( int i = 1 ; i <= m ; ++i ) {
		cin>> x[i] >> y[i] >> w[i];
		v[x[i]].push_back( y[i] ); v2[y[i]].push_back( x[i] );
	} 	 
	cin >> s >> K;
	dfs( s );
	for( int i = 1 ; i <= K ; ++i ) {
		ll s1; cin >> s1; dfs2( s1 ); b[i] = s1;
	}
	for( int i = 1 ; i <= n ; ++i ) fa[i] = i;
	for( int i = 1 ; i < K ; ++i ) fa[find( b[i] )] = find( b[i + 1] );
	for( int i = 1 ; i <= m ; ++i ) pos[i] = i;
	sort( pos + 1 , pos + m + 1 , cmp ); 
	for( int i = 1 ; i <= m ; ++i )
		if( vis[x[pos[i]]] && vis2[x[pos[i]]] && vis[y[pos[i]]] && vis2[y[pos[i]]] ) {
			if( find(  x[pos[i]] ) != find( y[pos[i]] ) ) {
				fa[find( x[pos[i]] )] = y[pos[i]];
			}else ans += w[pos[i]];
		}
	cout << ans;
    return 0;
}
