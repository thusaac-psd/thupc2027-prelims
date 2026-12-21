#include <bits/stdc++.h>

#define ll long long
#define maxn 10007 
using namespace std;

ll T , c[26]; string a , b;

int main() 
{
	ios :: sync_with_stdio( false );
	cin.tie( 0 );
	cin >> T;
	while( T -- ) {
		cin>> a >> b;
		for( int i = 0 ; i < 26 ; ++i ) c[i] = 0;
		for( int i = 0 ; i < a.size() ; ++i ) c[a[i] - 'a'] ++;
		
		for( int i = 0 ; i < b.size() ; ++i ) c[b[i] - 'a'] ++;
		ll o = 0;
		for( int i = 0 ; i < 26 ; ++i ) if( c[i] % 2 == 1 ) o = 1;
		if( o ) cout << 0; else cout << 1;
	} 
    return 0;
}
