#include <bits/stdc++.h>

#define ll long long
#define maxn 1000007 
using namespace std;

ll n , m , a[maxn]; 

int main() 
{
	//ios :: sync_with_stdio( false );
	//cin.tie( 0 );
	cin >> n; m = ( n + 1 ) / 2;
	cout << m << endl; 
	for( int i = 1 ;i <= m ; ++i ) cout << i << " " << i + m - 1 << endl;
	for( int i = 1 ;i <= m ; ++i ) {
		char ch; cin >> ch; a[i] = ch - '0';
	}ll o = 0;
	for( int i = 1 ; i <= m ; ++i ) if( a[i] ) o = 1;
	if( !o ) cout << n;
	else {
		if( a[1] ) {
			ll o = 0;
			for( int i = 1 ; i <= m ; ++i ) if( a[i] ) o = i;
			cout << o;
		}else {
			ll o = 0;
			for( int i = 1 ; i <= m ; ++i ) if( a[i] ) { o = i; break; }
			cout << o + m - 1;
		}
	} 
    return 0;
}
