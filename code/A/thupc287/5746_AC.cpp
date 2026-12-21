#include <bits/stdc++.h>
using namespace std;
#ifdef __unix__
#define gc getchar_unlocked
#define pc putchar_unlocked
#else
#define gc _getchar_nolock
#define pc _putchar_nolock
#endif
#define int long long//
#define rep(i,b,e) for(int i=(b);i<=(e);i++)
#define repd(i,b,e) for(int i=(b);i>=(e);i--)
#define repi(x,it) for(auto it:x)
#define all(x) x.begin(),x.end()
inline int in(){
    int r=0;bool f=0;char c=gc();
    while(c<'0'||c>'9')f|=(c=='-'),c=gc();
    while(c>='0'&&c<='9')r=r*10+(c-'0'),c=gc();
    return f?-r:r;
}
inline void out(int x){
    if(x<0)pc('-'),x=-x;
    if(x<10)pc(x+'0');
    else out(x/10),pc(x%10+'0');
}
inline void getmax(int&x,int y){x=y>x?y:x;}
inline void getmin(int&x,int y){x=y<x?y:x;}
const int N=1e6+5;
const int M=1e9+7;
const int INF=1e18;
int mpow(int x,int a){int r=1;while(a){if(a&1)r=r*x%M;x=x*x%M,a>>=1;}return r;}
map<char,int>pa,pb;
signed main(){
    int t=in();
    while(t--){
        string a,b;cin>>a>>b;
        pa.clear(),pb.clear();
        repi(a,it)pa[it]++;
        repi(b,it)pb[it]++;
        bool tg=0;
        rep(c,'a','z')if((pa[c]&1)!=(pb[c]&1))tg=1;
        if(tg)pc('0');else pc('1');
    }
    return 0;
}