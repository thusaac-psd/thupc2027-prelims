#include <bits/stdc++.h>
template <typename T>inline void read(T& x){x=0;int f=1,ch=getchar();for(;!isdigit(ch);ch=getchar())if(ch=='-')f=-1;for(;isdigit(ch);ch=getchar())x=x*10+ch-'0';x*=f;}
template <typename... Args>inline void read(Args&... args){(read(args), ...);}
template <typename T>inline void write(T x){static int sta[40];int top=0;if(!x){putchar('0');return;}if(x<0)putchar('-'),x=-x;while(x)sta[++top]=x%10,x/=10;while(top)putchar(sta[top--]+'0');}
template <typename T>inline void print(T x,char ch='\n'){write(x);putchar(ch);}
template <typename... Args>inline void print(Args... args){((write(args), putchar(' ')), ...);putchar('\n');}
inline void nl(){putchar('\n');}
template <typename T>inline void gmin(T& a,T b){if(a>b)a=b;}
template <typename T>inline void gmax(T& a,T b){if(a<b)a=b;}
template <typename T>inline T lb(T x){return x&(-x);}
using namespace std;
typedef __int128 lll;
typedef long long ll;
typedef unsigned long long ull;

#define int ll
typedef pair<int,int> pii;
#define go ios::sync_with_stdio(0);cin.tie(nullptr)
#ifndef LOCAL
#define endl "\n"
#endif
#define debug(x) cout<<#x<<": "<<(x)<<endl
#define vdebug(v) cout<<#v<<": ";for(auto &x:v)cout<<x<<' ';cout<<endl






signed main(){//%lld
	cout<<"Mirror";
	
	
	
	return 0;
}