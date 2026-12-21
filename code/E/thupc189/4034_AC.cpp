#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define inf INT_MAX
#define fr(i,l,r) for (i=(l); i<=(r); i++)
#define rfr(i,l,r) for (i=(l); i>=(r); i--)
template<typename T>inline void read(T &n){
    T w=1; n=0; char ch=getchar();
    while (!isdigit(ch) && ch!=EOF){ if (ch=='-') w=-1; ch=getchar(); }
    while (isdigit(ch) && ch!=EOF){ n=(n<<3)+(n<<1)+(ch&15); ch=getchar(); }
    n*=w;
}
template<typename T>inline void write(T x){
    if (x==0){ putchar('0'); return ; }
    T tmp;
    if (x>0) tmp=x;
    else tmp=-x;
    if (x<0) putchar('-');
    char F[105];
    long long cnt=0;
    while (tmp){
        F[++cnt]=tmp%10+48;
        tmp/=10;
    }
    while (cnt) putchar(F[cnt--]);
}
#define Min(x,y) x = min(x,y)
#define Max(x,y) x = max(x,y)
//基础配置=================================================================================
const ll N = 100005;
ll n,m;
string s;
int main(){
//	freopen(".in","r",stdin);
//	freopen(".out","w",stdout);
    ll i,j;
    cin>>n;
    printf("%lld\n",(n+1)/2);
    fr(i,1,(n+1)/2) printf("%lld %lld\n",i,i+(n-1)/2);
    fflush(stdout);
    cin>>s;
    ll t = 0;
    fr(i,0,(n-1)/2-1){
        if (s[i]!=s[i+1]){
            if (s[i]=='1') t = i+1;
            else t = i+2+(n-1)/2;
        }
    }
    if (!t){
        if (s[0]=='1') t = (n+1)/2;
        else t = n;
    }
    printf("%lld\n",t);
    return 0;
}
//g++ a.cpp -o a -Wall -Wl,--stack=512000000 -std=c++11 -O2
//python ito_testing_tool.py 1.in a