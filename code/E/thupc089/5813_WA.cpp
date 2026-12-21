#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
typedef long double ld;
typedef pair<int, int> PII;

signed main ( ) {
	int n; cin >> n;
	cout << n << endl; cout . flush ( );
	for ( int i = 1; i <= n; ++i ) {
		cout << i << ' ' << i << endl;
	} char ch;
	for ( int i = 1; i <= n; ++i ) {
		cin >> ch;
        if ( ch == '1' ) cout << i << endl;
	}
	return 0;
}

