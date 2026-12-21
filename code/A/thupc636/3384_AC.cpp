#include<bits/stdc++.h>
#define pow power
#define ll long long
#define ull unsigned long long
using namespace std;
template<typename T>void read(T &x)
{
    x=0;int f=1;
    char c=getchar();
    for(;!isdigit(c);c=getchar()) if(c=='-') f=-1;
    for(;isdigit(c);c=getchar()) x=(x<<3)+(x<<1)+c-'0';
    x=x*f;
}
template<typename T>inline void write(T x)
{
    if(x==0)
    {
        putchar('0');
        return;
    }
    int len=0;
    short c[55];
    if(x<0) x=-x,putchar('-');
    while(x) c[len++]=x%10+'0',x/=10;
    while(len--) putchar(c[len]);
}
template<typename T>void writeln(T x)
{
    write(x);
    putchar('\n');
}
template<typename T>void writesp(T x)
{
    write(x);
    putchar(' ');
}
string s,t;
int buc[205];
void solve(){
    cin>>s>>t;
    for(char c:s) buc[c]++;
    for(char c:t) buc[c]--;
    int fl=1;
    for(int i='a';i<='z';i++){
        if(buc[i]&1) fl=0;
        buc[i]=0;
    }
    write(fl);
}
int main(){
    // freopen("A.in","r",stdin);
    int T;
    read(T);
    while(T--) solve();
    return 0;
}