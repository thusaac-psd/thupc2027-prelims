#include<bits/stdc++.h>
using namespace std;
template <typename T>
inline void read(T &x){
    x=0;
    int f=1;	
    char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)) x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
    x*=f;
    return ;
}
template <typename T>
inline void write(T x){
    if(x<0) putchar('-'),x=-x;
    if(x>9) write(x/10);
    putchar(x%10+'0');
    return ;
}
bool Mbe;
#define fi first
#define se second
#define chkmin(x,y) (x=min(x,y))
#define chkmax(x,y) (x=max(x,y))
typedef long long ll;
typedef unsigned long long ull;		 
typedef __int128 i128;
typedef pair<int,int> PII; 
typedef pair<ll,int> PLI;
const int N=1e6+5;
int n;
char s[N];
void report(int p){
    write(p),putchar('\n'),fflush(stdout);
}
void solve(){
    read(n);
    int m=(n+1>>1);
    write(m),putchar('\n');
    for(int i=1;i<=m;++i) write(i),putchar(' '),write(i+m-1),putchar('\n');
    fflush(stdout);
    scanf("%s",s+1);
    int p=0;
    if(s[1]=='1'&&s[m]=='1') report(m);
    else if(s[1]!='1'&&s[m]!='1') report(n);
    else if(s[1]=='1'){
        p=1;
        while(s[p]=='1') ++p;
        report(p-1);
    }
    else{
        p=m;
        while(s[p]=='1') --p;
        report(p+m);
    }
}   
bool Med;
int main(){
    int c=1,T=1;
    while(T--) solve();
    return 0;
}