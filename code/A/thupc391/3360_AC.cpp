#include<bits/stdc++.h>
namespace xcy{
const int MAXN=1000005;
typedef long long ll;
typedef std::pair<ll,ll> sp;
#define fi first
#define se second
#define emp emplace
#define emb emplace_back
#define ppb pop_back
#define vc std::vector
ll a[26],t,n,m,i,j,k,l; 

namespace FIO{char B[1<<20],*S=B,*T=B;}
#define getchar() (FIO::S==FIO::T&&(FIO::T=(FIO::S=FIO::B)+fread(FIO::B,1,1<<20,stdin),FIO::S==FIO::T)?EOF:*FIO::S++)
inline void fread(ll &X){ll A=1;X=0;char C=getchar();while(!isdigit(C)&&C!='-')C=getchar();if(C=='-')A=-1,C=getchar();while(isdigit(C))X=(X<<1)+(X<<3)+(C^48),C=getchar();X*=A;}
inline void fout(ll X,char Ch=' '){if(X<0)putchar('-'),X=-X;if(!X){putchar('0'),putchar(Ch);return;}char C[25]{};int Len=0;while(X)C[++Len]=X%10+'0',X/=10;for(;Len;--Len)putchar(C[Len]);putchar(Ch);}

int mian()
{
	fread(t);while(t--){memset(a,0,sizeof(a));
	i=getchar();while(!isalpha(i))i=getchar();while(isalpha(i))a[i-'a']^=1,i=getchar();
	i=getchar();while(!isalpha(i))i=getchar();while(isalpha(i))a[i-'a']^=1,i=getchar();
	for(i=0;i<26;++i)if(a[i]){putchar('0');goto nxt;}putchar('1');nxt:{}
	}putchar('\n');return 0;
}}
int main(){return xcy::mian();}
