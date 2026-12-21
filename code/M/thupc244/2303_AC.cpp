#include<bits/stdc++.h>
#define int long long
using namespace std;
const int MOD = 998244353,inv2 = (MOD + 1) / 2;
char buf[1<<21],*p1,*p2;
#define gc() getchar()
template <typename T>
inline void read(T& x){
    x = 0;
    int f = 1;
    char ch = gc();
    while(!isdigit(ch)){
        if(ch == '-') f = -1;
        ch = gc();
    }
    while(isdigit(ch)){
        x = (x << 1) + (x << 3) + ch - '0';
        ch = gc();
    }
    x *= f;
}
template <typename T>
inline void write(T x){
    if(x < 0) putchar('-'),x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}
int qpow(int a,int b,int P = MOD){
    int res = 1;
    for( ; b; b >>= 1){
        if(b & 1) res = (res * a) % P;
        a = (a * a) % P;
    }
    return res;
}

signed main(){
	printf("Mirror");
    return 0;
}