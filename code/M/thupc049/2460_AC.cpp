#include <bits/stdc++.h>
#define int long long
using namespace std;

inline int read()
{
	register int x = 0, f = 1;
	register char c = getchar();
	while(c < '0' || c > '9'){if(c == '-')f = -1;c = getchar();}
	while(c <= '9' && c >= '0'){x = x * 10 + c - '0';c = getchar();}
	return x * f;
}

inline void _write(int x){if(x)_write(x / 10), putchar(x % 10 + '0');return;}

inline void write(int x){if(!x)putchar('0');if(x < 0)putchar('-');_write(x > 0 ? x : -x);return;}



signed main()
{
	cout << "Mirror";
	return 0;
}
