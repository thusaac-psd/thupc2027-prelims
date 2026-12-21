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
// Between a glass jellyfish and a glass;which one is meaningful?
	template < typename T > inline T read ( ) {
		T x = 0, f = 1;
		char ch = getchar ( );
		while ( ch < '0' || ch > '9' ) { if ( ch == '-' ) f = -1; ch = getchar ( ); }
		while ( ch >= '0' && ch <= '9' ) { x = ( x << 1 ) + ( x << 3 ) + ( ch - '0' ); ch = getchar ( ); }
		return x * f;
	}
// Snow Whtie and the Mermaid;which one is worth praising?
	template < typename T> inline void write ( T x, char en = '\n' ) {
		if ( outpos >= BUF_SIZE - 32 ) { fwrite ( outbuf, 1, outpos, stdout ); outpos = 0;}
		if ( x < 0 ) { outbuf [ outpos++ ] = '-'; x = -x; }
		char temp [ 64 ]; int len = 0;
		do { temp [ len++ ] = x % 10 + '0'; x /= 10; } while ( x );
		while ( len-- ) outbuf [ outpos++ ] = temp [ len ];
		outbuf [ outpos++ ] = en;
	}
	inline void flush ( ) { if ( outpos ) fwrite ( outbuf, 1, outpos, stdout ); outpos = 0;}
// Romance,ideals,friendship;which one should be remembered?
	inline int read_str ( char *s ) {
		int len = 0; char ch = getchar ( );
		while ( ch <= ' ' && ch != EOF ) ch = getchar ( );
		while ( ch > ' ' && ch != EOF ) { s [ len++ ] = ch; ch = getchar ( ); }
		s [ len ] = '\0';
		return len;
	}
// Survival,atonement,death;which one do you crave?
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

i64 x [ 4 ], y [ 4 ], u [ 4 ], v [ 4 ]; 
bool flag;/*
void trans ( i64 A, i64 B, i64 C, i64 &x, i64 &y ) {
	int x0 = x, y0 = y;
	if ( ( ( B * B - A * A ) * x0 -2 * A * B * y0 - 2 * A * C ) % ( A * B ) ) return;
	if ( ( ( B * B - A * A ) * y0 -2 * A * B * x0 - 2 * A * C ) % ( A * B ) ) return;
	x = 1 / ( A * B ) * ( ( B * B - A * A ) * x0 -2 * A * B * y0 - 2 * A * C );
	y = 1 / ( A * B ) * ( ( B * B - A * A ) * y0 -2 * A * B * x0 - 2 * A * C );
	return;
}*/
void dfs ( int dep ) {
	if ( x [ 3 ] - x [ 1 ] == u [ 3 ] - u [ 1 ] && y [ 3 ] - y [ 1 ] == v [ 3 ] - v [ 1 ] ) {
		if ( x [ 3 ] - x [ 2 ] == u [ 3 ] - u [ 2 ] && y [ 3 ] - y [ 2 ] == v [ 3 ] - v [ 2 ] ) {
			if ( x [ 2 ] - x [ 1 ] == u [ 2 ] - u [ 1 ] && y [ 2 ] - y [ 1 ] == v [ 2 ] - v [ 1 ] ) {
				int x1 = x [ 1 ], x2 = x [ 2 ], x3 = x [ 3 ];
				int y1 = y [ 1 ], y2 = y [ 2 ], y3 = y [ 3 ];
				int disx = x1 + x2 + x3 - 2 * x1 - x1;
				int disy = y1 + y2 + y3 - 2 * y1 - y1;
				if ( ( ( x [ 1 ] == u [ 1 ] && disx == 0 ) || ( disx && ( x [ 1 ] - u [ 1 ] ) % disx == 0 ) ) ) {
					if ( ( y [ 1 ] == v [ 1 ] && disy == 0 ) || ( disy && ( y [ 1 ] - v [ 1 ] ) % disy == 0 ) ) {
						if ( labs ( ( x [ 1 ] - u [ 1 ] ) * disy ) == labs ( ( y [ 1 ] - v [ 1 ] ) * disx ) ) flag |= 1;
					}
				}
			}
		}
	}
	if ( ~dep ) {
		/*
		A = x1-x2,B=y1-y2,C=-x1*(x1-x2)-y1*(y1-y2)
		*/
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
		flag = 0, dfs ( 6 ); puts ( flag ? "Yes" : "No" );
	}
	return 0;
}