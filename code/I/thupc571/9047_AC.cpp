#include<bits/stdc++.h>
#define INF 999999999
#define N 1010
#define M 100010
#define ll long long
#define ld long double
#define il inline
#define space putchar(' ')
#define _for(i,u,v) for(int i=(u);i<=(v);i++)
#define for_(i,u,v) for(int i=(u);i>=(v);i--)
#define me(u,v) memset(u,v,sizeof(u))
using namespace std;
#define int ll
il ll read(){	ll x=0,f=1;	char ch=getchar/*_unlocked*/();	while(!isdigit(ch)){ if(ch == '-') f=-1; ch=getchar/*_unlocked*/();	}	while(isdigit(ch)){	x=(x << 1)+(x << 3)+(ch ^ 48);	ch=getchar/*_unlocked*/(); }	return x*f; }
il void write(ll x){	if(x<0) putchar('-'),x=-x;	if (x>9) write(x/10);	putchar(x%10+'0'); }
il char readc(){char ch=getchar(); while(ch==' '||ch=='\n'||ch=='\r') ch=getchar(); return ch; }
il void reads(char *s,int len){ _for(i,1,len){ char ch=getchar(); while(ch<'0'||ch>'9') ch=getchar(); s[i]=ch; } }
int ax[4],ay[4],nx[4],ny[4];
signed main(){
    //freopen("zxl.in","r",stdin);
    //freopen("zxl.out","w",stdout);
    //g++ -o zxl zxl.cpp       ./zxl
    //system("fc zxl.ans zxl.out \n");
    ios::sync_with_stdio(0);
//	.tie(nullptr);
    int T=read();
    for(int t=1;t<=T;t++){
        _for(i,1,3) ax[i]=read(),ay[i]=read();
        _for(i,1,3) nx[i]=read(),ny[i]=read();
        ll px=ax[2]*1ll+ax[3]-ax[1]*2ll,py=ay[2]*1ll+ay[3]-ay[1]*2ll;
        ll lx=3ll*(ax[2]-ax[1]),ly=3ll*(ay[2]-ay[1]);
        ll a=px, b=lx, c=py, d=ly, y_1 = nx[1] - ax[1], y2 = ny[1] - ay[1];
        if(1ll*(ny[3]-ny[1])*(nx[2]-nx[1])==1ll*(ny[2]-ny[1])*(nx[3]-nx[1])){
            puts("No"); continue;
        }
		if((ax[1]-ax[2]!=nx[1]-nx[2]||ay[1]-ay[2]!=ny[1]-ny[2])&&(nx[1]-nx[2]!=ax[3]-ax[1]||ny[1]-ny[2]!=ay[3]-ay[1])&&(ny[1]-ny[2]!=ay[2]-ay[3]||nx[1]-nx[2]!=ax[2]-ax[3])){
            puts("No"); continue;
        } if((ny[1]-ny[3]!=ay[3]-ay[2]||nx[1]-nx[3]!=ax[3]-ax[2])&&(ny[1]-ny[3]!=ay[1]-ay[3]||nx[1]-nx[3]!=ax[1]-ax[3])&&(ny[1]-ny[3]!=ay[2]-ay[1]||nx[1]-nx[3]!=ax[2]-ax[1])){
            puts("No");  continue;
        }
        // cerr << "CENA! " << t << ": "  << a << ' ' << b << ' ' << y_1 << ' ' << c << ' ' << d << ' ' << y2 << '\n';
        // a b c d y_1 y2
        if (a < c) {
        	swap(a, c);
        	swap(b, d);
        	swap(y_1, y2);
		}
		if (!c||!d||!y2) {
            goto _;
		}
        if ((a % c == 0 && b % d == 0 && y_1 % y2 == 0) && (a / c == b / d && b / d == y_1 / y2) ) {
       		ll d1 = __gcd(a, b), d2 = __gcd(c, d);

			if (y_1 % d1 == 0 && y2 % d2 == 0) {
                // cerr << "Y3 " << a << ' ' << b << ' ' << y_1 << ' ' << c << ' ' << d << ' ' << y2 << '\n';
                puts("Yes");
			} else { puts("No");
                // cerr << "N3 " << a << ' ' << b << ' ' << y_1 << ' ' << c << ' ' << d << ' ' << y2 << '\n';
            }
            continue;
		}
        _:;
		if (a * d == b * c) {
			puts("No");
			continue;
		}
		if (__gcd(y_1 * d - y2 * b, a * y2 - c * y_1) % (a * d - b * c))  {
			puts("No");
			continue;
		}
		puts("Yes");
        //ll rx=3ll*(ax[3]-ax[1]),ry=3ll*(ay[3]-ay[1]);

//		 puts("Yes");
    }
    // cerr<<__gcd((ll)(1ll * 1e18), (ll)(1ll * 5e17));
    //fclose(stdin);  CSP 2025 S warn: 1. write break Not continue , 2. don't write insurance before accepted
    //fclose(stdout); Windows!=Linux 2026 me! kij! don't think about T4 or high points in T3 in NoIP!
 return 0;
}
