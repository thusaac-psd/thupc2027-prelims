#include<iostream>
#include<cstring>
#define ll long long
using namespace std;
const int N=1e6+5;
int n,m;
int ca[26],cb[26];
char a[N],b[N];

void Debug(){ cerr<<endl;}
template<typename T,typename... Ts>
void Debug(const T &arg,const Ts&... args){ cerr<<arg<<' ',Debug(args...);}

inline int read(){
    int x=0,f=0;
    char c=getchar();
    for(;c<48||c>57;c=getchar()) f|=(c=='-');
    for(;c>=48&&c<=57;c=getchar()) x=(x<<3)+(x<<1)+c-48;
    return f==1?-x:x;
}

void solve(){
    scanf("%s%s",a+1,b+1);
    n=strlen(a+1),m=strlen(b+1);
    for(int i=0;i<26;i++) ca[i]=cb[i]=0;
    for(int i=1;i<=n;i++) ca[a[i]-'a']^=1;
    for(int i=1;i<=m;i++) cb[b[i]-'a']^=1;
    for(int i=0;i<26;i++){
        if(ca[i]!=cb[i]){ putchar('0');return;}
    }
    putchar('1');
}

int main(){
    int o,T=read();
    while(T--) solve();
    return 0;
}
/*

g++ A.cpp -o A -std=c++14 -static -O2

*/