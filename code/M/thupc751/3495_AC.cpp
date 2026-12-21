#include <bits/stdc++.h>

#define int long long
#define up(i ,x ,y) for(int i = x ; i <= y ; i ++)
#define dn(i ,x ,y) for(int i = x ; i >= y ; i --)
#define inf 2e18
#define lowbit(x) (x & -x)
#define PII pair <int ,int>
#define fir first
#define sec second
#define Mp make_pair

using namespace std;

inline int read() {int x = 0 ; char c = getchar() ; bool w = 0;while(c < '0' || c > '9') {	w |= (c == '-') ,c = getchar();} while(c >= '0' && c <= '9') {x = (x << 1) + (x << 3) + (c ^ 48) ,c = getchar();} return w ? -x : x;} 
inline void write(int x) {if(x < 0) x = -x ,putchar('-') ; if(x > 9) write(x / 10);putchar(x % 10 | 48);}
inline void writesp(int x) {write(x) ,putchar(' ');}
inline void writeln(int x) {write(x) ,putchar('\n');}

const int N = 5e5 + 10;
int n ,m ,suma[30] ,sumb[30];

namespace lolcrying {

	signed main(){

        puts("Mirror") ;
        
        return 0 ; 
	}
} signed main(){

//	freopen(".in" ,"r" ,stdin);
//	freopen(".out" ,"w" ,stdout);
	
	int T = 1;
	// int T = read();
	
	while(T --) lolcrying :: main();
	
	return 0 ; 
	
}