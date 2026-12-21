#include <bits/stdc++.h>

#define ll int
#define maxn 4000007
using namespace std;

ll T , n , a[maxn] , A , t[maxn * 2] , r[maxn] , q[maxn] , ans[maxn] , b[maxn] , w[maxn];

int main() 
{
	ios :: sync_with_stdio( false );
	cin.tie( 0 );
	cin >> T;
	while( T -- ) {
		cin >> n;
		for( int i = 1 ; i <= n ; ++i ) cin >> a[i];
		int len = 0; A = 0;
		for( int i = 1 ; i <= n ; ++i ) q[i] = q[i - 1] + ( a[i] == i );
		while( ( 1 << len ) <= n ) {
			for( int i = 0 ; i < ( 1 << len ) * 2; ++i ) t[i] = -1;
			for( int i = 0 ; i < ( 1 << len ) ; ++i ) {
				r[i] = ( r[i >> 1] >> 1 ) + ( ( i & 1 ) << ( len - 1 ) );
				t[i - r[i] + ( 1 << len )] = i;
				for( int j = 0 ; j < ( len + 1 ) / 2 ; ++j )
					if( i & ( 1 << j ) )
						if( i & ( 1 << ( len - 1 - j ) ) ) {
							b[i] += ( 1 << j );
						}
			}
			for( int i = 1 ; i < ( 1 << ( ( len + 1 ) / 2 )  ) ; ++i ) {
				w[i] = w[i - ( i & -i )];
				ll tmp = ( i & -i );
				if( tmp != ( 1 << ( len - 1 ) ) / tmp ) w[i] +=  tmp +  ( 1 << ( len - 1 ) ) / tmp; else w[i] += tmp;
			}
			for( int i = 1 ; i <= n ; ++i ) ans[i] = 0; 
			for( int i = 1; i <= n ; ++i ) {
				if( ( 1 << len ) + i - a[i] >= 0 && i - a[i] < ( 1 << len ) ) {
					ll tmp = t[( 1 << len ) + i - a[i]];
					if( tmp >= 0 ) {
						ll x = tmp;
						tmp = b[tmp];
						for( int j = tmp ; j ; j = ( j - 1 ) & tmp ) {
							ans[i - ( x - w[j] )] ++;
						}
						ans[i - x] ++;
					}
				}
			}
			for( int i = 1; i <= n - ( 1 << len ) + 1; ++i )
				A = max( A , ans[i] + q[i - 1] + q[n] - q[i + ( 1 << len ) - 1 ] );
			len ++; 
		}
		cout << A << "\n";
	}
    return 0;
}
