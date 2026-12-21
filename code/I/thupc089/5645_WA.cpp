#include<bits/stdc++.h>
using namespace std;
typedef long long i64;
typedef long double ld;
typedef pair<int, int> PII;

namespace IO {
	const int BUF_SIZE = 1 << 20;
	char inbuf [ BUF_SIZE ], outbuf [ BUF_SIZE ];
	char *p1 = inbuf, *p2 = inbuf;
	int outpos = 0;
	inline char getchar ( ) {
		if ( p1 == p2 ) {
			p1 = inbuf, p2 = inbuf + fread ( inbuf, 1, BUF_SIZE, stdin );
			if ( p1 == p2 ) return EOF;
		}return *p1++;
	}
	template < typename T > inline T read ( ) {
		T x = 0, f = 1;
		char ch = getchar ( );
		while ( ch < '0' || ch > '9' ) { if ( ch == '-' ) f = -1; ch = getchar ( ); }
		while ( ch >= '0' && ch <= '9' ) { x = ( x << 1 ) + ( x << 3 ) + ( ch - '0' ); ch = getchar ( ); }
		return x * f;
	}
	template < typename T> inline void write ( T x, char en = '\n' ) {
		if ( outpos >= BUF_SIZE - 32 ) { fwrite ( outbuf, 1, outpos, stdout ); outpos = 0;}
		if ( x < 0 ) { outbuf [ outpos++ ] = '-'; x = -x; }
		char temp [ 64 ]; int len = 0;
		do { temp [ len++ ] = x % 10 + '0'; x /= 10; } while ( x );
		while ( len-- ) outbuf [ outpos++ ] = temp [ len ];
		outbuf [ outpos++ ] = en;
	}
	inline void flush ( ) { if ( outpos ) fwrite ( outbuf, 1, outpos, stdout ); outpos = 0;}
	inline int read_str ( char *s ) {
		int len = 0; char ch = getchar ( );
		while ( ch <= ' ' && ch != EOF ) ch = getchar ( );
		while ( ch > ' ' && ch != EOF ) { s [ len++ ] = ch; ch = getchar ( ); }
		s [ len ] = '\0';
		return len;
	}
	inline void write ( const char *s, char en = '\n' ) {
		while ( *s ) { outbuf [ outpos++ ] = *s++; if ( outpos >= BUF_SIZE - 32 ) flush ( ); }
		outbuf [ outpos++ ] = en; if ( outpos >= BUF_SIZE - 32 ) flush ( );
	}
	inline int read_str ( string &s ) {
		s = ""; char ch = getchar ( );
		while ( ch <= ' ' && ch != EOF ) ch = getchar ( );
		while ( ch > ' ' && ch != EOF ) { s += ch; ch = getchar ( ); }
		return s.length ( );
	}
	inline void write_str ( const string &s ) {
		for ( char c : s ) {
			outbuf [ outpos++ ] = c;
			if ( outpos >= BUF_SIZE - 32 ) { fwrite ( outbuf, 1, outpos, stdout ); outpos = 0; }
		}
	}
}using namespace IO;
#define int i64
i64 x [ 4 ], y [ 4 ], u [ 4 ], v [ 4 ]; 
bool flag;
void dfs ( int dep ) {
	if ( x [ 3 ] - x [ 1 ] == u [ 3 ] - u [ 1 ] && y [ 3 ] - y [ 1 ] == v [ 3 ] - v [ 1 ] ) {
		if ( x [ 3 ] - x [ 2 ] == u [ 3 ] - u [ 2 ] && y [ 3 ] - y [ 2 ] == v [ 3 ] - v [ 2 ] ) {
			if ( x [ 2 ] - x [ 1 ] == u [ 2 ] - u [ 1 ] && y [ 2 ] - y [ 1 ] == v [ 2 ] - v [ 1 ] ) {
				i64 x1 = x [ 1 ], x2 = x [ 2 ], x3 = x [ 3 ];
				i64 y1 = y [ 1 ], y2 = y [ 2 ], y3 = y [ 3 ];
				i64 disx = x1 + x2 + x3 - 2 * x1 - x1; disx *= 2; 
				i64 disy = y1 + y2 + y3 - 2 * y1 - y1; disy *= 2;
				bool f = 0;
				if ( ( ( x [ 1 ] == u [ 1 ] && disx == 0 ) || ( disx && ( x [ 1 ] - u [ 1 ] ) % disx == 0 ) ) ) {
					if ( ( y [ 1 ] == v [ 1 ] && disy == 0 ) || ( disy && ( y [ 1 ] - v [ 1 ] ) % disy == 0 ) ) {
						// zako 必要性探路
						if ( disx == 0 || disy == 0 ) flag |= 1;
						else {
							int cntx = ( x [ 1 ] - u [ 1 ] ) / disx, cnty = ( y [ 1 ] - v [ 1 ] ) / disy;
							if ( ! ( cntx - cnty & 1 ) ) flag |= 1;
						}
					}
				}
			}
		}
	}
	if ( ~dep ) {
		int x1 = x [ 1 ], x2 = x [ 2 ], x3 = x [ 3 ];
		int y1 = y [ 1 ], y2 = y [ 2 ], y3 = y [ 3 ];
		for ( int i = 1; i <= 3; ++i ) {
			x [ i ] = x1 + x2 + x3 - 2 * x [ i ];
			y [ i ] = y1 + y2 + y3 - 2 * y [ i ];
			dfs ( dep - 1 );
			x [ i ] = x1 + x2 + x3 - 2 * x [ i ];
			y [ i ] = y1 + y2 + y3 - 2 * y [ i ];
		}
	} return;
}

signed main ( ) {
	for ( int tt = read < int > ( ); tt; --tt ) {
		for ( int i = 1; i <= 3; ++i ) x [ i ] = read < i64 > ( ), y [ i ] = read < i64 > ( );
		for ( int i = 1; i <= 3; ++i ) u [ i ] = read < i64 > ( ), v [ i ] = read < i64 > ( );
//		flag = 0, dfs ( 6 ); puts ( flag ? "Yes" : "No" );
		i64 S1 = ( x [ 2 ] - x [ 1 ] ) * ( y [ 3 ] - y [ 1 ] ) - ( x [ 3 ] - x [ 1 ] ) * ( y [ 2 ] - y [ 1 ] );
		i64 S2 = ( u [ 2 ] - u [ 1 ] ) * ( v [ 3 ] - v [ 1 ] ) - ( u [ 3 ] - u [ 1 ] ) * ( v [ 2 ] - v [ 1 ] );
		puts ( S1 == S2 ? "Yes" : "No" );
	}
	return 0;
}