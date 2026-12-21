#include<bits/stdc++.h>
#define ll long long
#define mid ((lf+rt)>>1)
#define pii pair<int,int>
#define int ll
#define lowbit(x) ((x)&(-(x)))
using namespace std;
inline ll read()
{
    ll t=0,f=1;char h=getchar();
    while(!isdigit(h))(h=='-')&&(f=-1),h=getchar();
    while(isdigit(h))t=(t<<1)+(t<<3)+(h^48),h=getchar();
    return t*f;
}
void write(ll x)
{
    if(x<0)putchar('-'),x=-x;if(x>9)write(x/10);putchar(x%10+'0');
}
const int N=1e5+100; 
signed main()
{
//	int t=1;
//	while(t--)solve();
puts("Mirror");
	return 0;
}