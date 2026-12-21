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
int n,m,l[N],r[N],res[N];
string s;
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
signed main(){
    n=read();if(n==1)writeln(0),exit(0);writeln((n+1)/2);
    for(int i=1;i<=(n+1)/2;i++)writesp(l[i]=i),writeln(r[i]=i+n/2-1);
    cout.flush();cin>>s;
    for(int i=1;i<=s.size();i++){
        if(s[i-1]=='1')res[l[i]]++,res[r[i]+1]--;
        else{
            res[1]++,res[l[i]]--;
            res[r[i]+1]++,res[n+1]--;
        }
    }
    for(int i=1;i<=n;i++)res[i]+=res[i-1];
    for(int i=1;i<=n;i++)
        if(res[i]==(n+1)/2){writeln(i);break;}
    return 0;
}