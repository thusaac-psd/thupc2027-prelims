#include <bits/stdc++.h>
// #define BIG
#define MID
#ifdef BIG
#define int __int128
#endif
#ifdef MID
#define int long long
#endif
using namespace std;
const int N=2e5+5;
int n,m,l[N],r[N],G[N];
inline int read(){
    int ret=0,f=1;
    char c=getchar();
    while(!isdigit(c)){if(c=='-')f=-f;c=getchar();}
    while(isdigit(c)){ret=ret*10+c-'0';c=getchar();}
    return ret*f;
}
inline void write(int x){
    if(x<0)putchar('-'),x=-x;
    if(x>9)write(x/10);
    putchar(x%10+'0');
}
inline void writesp(int x){write(x),putchar(' ');}
inline void writeln(int x){write(x),putchar('\n');}
inline int lowbit(int x){return x&-x;}
signed main(){
    n=read(),G[0]=0,G[1]=1;bool op=0;
    for(int i=2;i<n;i++,op^=1){
        if(op)G[i]=G[i-1]^lowbit(G[i-1]);
        if(!op)G[i]=G[i-1]^(lowbit(G[i-1])<<1);
    }
    for(int j=0;j<=30;j++){
        int lst=0;
        for(int i=0;i<n;i++)
            if((G[i]&1<<j)&&!lst)lst=i;else if(!(G[i]&1<<j)&&lst)m++,l[m]=lst+1,r[m]=i,lst=0;
        if(lst)m++,l[m]=lst+1,r[m]=n;
    }writeln(m);
    for(int i=1;i<=m;i++)writesp(l[i]),writeln(r[i]);
    return 0;
}