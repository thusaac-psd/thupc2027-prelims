#include<bits/stdc++.h>
using namespace std;
#define int long long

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

int tot[10],x [ 4 ], y [ 4 ], u [ 4 ], v [ 4 ],xx[4],yy[4]; 
bool flag,vis[10];
int a1,b1,a2=0,b2;
void dfs ( int dep ) {
	if ( x [ 3 ] - x [ 1 ] == u [ 3 ] - u [ 1 ] && y [ 3 ] - y [ 1 ] == v [ 3 ] - v [ 1 ] ) {
		if ( x [ 3 ] - x [ 2 ] == u [ 3 ] - u [ 2 ] && y [ 3 ] - y [ 2 ] == v [ 3 ] - v [ 2 ] ) {
			if ( x [ 2 ] - x [ 1 ] == u [ 2 ] - u [ 1 ] && y [ 2 ] - y [ 1 ] == v [ 2 ] - v [ 1 ] ) {
				int disx=u[1]-x[1],disy=v[1]-y[1];
				if (a1==0){
                    if (disx==0){
                        if (b1==0&&b2==0){
    						if (disy==0){
    							flag=1;
    							return ;
    						}
    					}else{
    						int qwq=__gcd(b1,b2);
    						if (disy%qwq==0){
    							flag=1;
    							return ;
    						}
    					}
                    }
				}else if (disx%a1==0){
                    int qwq=disx/a1;
                    if (((disy-b1*qwq)==0&&b2==0)||(disy-b1*qwq)%b2==0){
                        flag=1;
                        return ;
                    }
                }
			}
		}
	}
	if ( ~dep ) {
		for ( int i = 1; i <= 3; ++i ) {
            if (tot[i]==2) continue;
			x [ i ] = x[1] + x[2] + x[3] - 2 * x [ i ];
			y [ i ] = y[1] + y[2] + y[3] - 2 * y [ i ];
            tot[i]++;
			dfs ( dep - 1 );
            tot[i]--;
			x [ i ] = x[1] + x[2] + x[3] - 2 * x [ i ];
			y [ i ] = y[1] + y[2] + y[3] - 2 * y [ i ];
		}
	} return;
}
inline int exgcd(int a,int b,int &x,int &y){
    if (b==0){
        x=1,y=0;
        return a;
    }
    int d=exgcd(b,a%b,x,y);
    int t=x;
    x=y;
    y=t-a/b*y;
    return d;
}
int a[10000],b[10000],cnt;
inline void gugugaga(){
    a1=b1=a2=b2=0;
	int x,y,n=cnt;
    if (a[1]==0) b2=b[1],a1=a[2],b1=b[2];
    else if(a[2]==0) b2=b[2],a1=a[1],b1=b[1];
    else a1=exgcd(a[1],a[2],x,y),b1=x*b[1]+y*b[2],b2=(a[2]/a1)*b[1]-b[2]*(a[1]/a1);
    for (int i=3;i<=n;i++){
        if (a[i]==0){
            b2=exgcd(b2,b[i],x,y);
        }else{
            if (a1==0) b2=exgcd(b1,b2,x,y),a1=a[i],b1=b[i];
            else{
                int A1=a1,A2=a[i],B1=b1,B2=b[i];
                a1=exgcd(A1,A2,x,y),b1=x*B1+y*B2,b2=exgcd(b2,(A2/a1)*B1-B2*(A1/a1),x,y);
            }
        }
    }
}
void gbc ( int dep ) {
    if ( x [ 3 ] - x [ 1 ] == u [ 3 ] - u [ 1 ] && y [ 3 ] - y [ 1 ] == v [ 3 ] - v [ 1 ] ) {
		if ( x [ 3 ] - x [ 2 ] == u [ 3 ] - u [ 2 ] && y [ 3 ] - y [ 2 ] == v [ 3 ] - v [ 2 ] ) {
			if ( x [ 2 ] - x [ 1 ] == u [ 2 ] - u [ 1 ] && y [ 2 ] - y [ 1 ] == v [ 2 ] - v [ 1 ] ) {
                a[++cnt]=x[1]-u[1];
                b[cnt]=y[1]-v[1];
            }
        }
    }
	if ( ~dep ) {
		for ( int i = 1; i <= 3; ++i ) {
            if (tot[i]==2) continue;
			x [ i ] = x[1] + x[2] + x[3] - 2 * x [ i ];
			y [ i ] = y[1] + y[2] + y[3] - 2 * y [ i ];
            tot[i]++;
			gbc ( dep - 1 );
            tot[i]--;
			x [ i ] = x[1] + x[2] + x[3] - 2 * x [ i ];
			y [ i ] = y[1] + y[2] + y[3] - 2 * y [ i ];
		}
	} return;
}
signed main ( ) {
	int tt;cin>>tt;
	while (tt--) {cnt=0;
		for ( int i = 1; i <= 3; ++i ) xx[i]=read < int > ( ), yy[i]=y [ i ] = read < int > ( );
		for ( int i = 1; i <= 3; ++i ) x [ i ] = u [ i ] = read < int > ( ), y [ i ] = v [ i ] = read < int > ( );
        gbc(6),gugugaga(),flag=0;
        for (int i=1;i<=3;i++) x[i]=xx[i],y[i]=yy[i];
        dfs(6);puts ( flag ? "Yes" : "No" );
	}
	return 0;
}
