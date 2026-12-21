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
const ll N = 300005;
ll n,m;
char ch[N];
ll a[N];
bool rev_flag;
vector<ll> opt;
bool check(){
    ll i,j;
    if (a[1]==a[2]) return true;
    if (a[n-1]==a[n]) return true;
    fr(i,1,n-2){
        if (a[i]==a[i+1] && a[i+1]==a[i+2]) return true;
    }
    return false;
}
void clr_work(){
    ll i,j;
    if (a[1] && a[2]){
        opt.push_back(1);
        a[1] = a[2] = 0;
    }
    if (a[n-1] && a[n]){
        opt.push_back(n);
        a[n-1] = a[n] = 0;
    }
    fr(i,1,n-2){
        if (a[i] && a[i+1] && a[i+2]){
            opt.push_back(i+1);
            a[i] = a[i+1] = a[i+2] = 0;
        }
    }
}
void solve(){
    ll i,j,pos;
    fr(pos,1,n-2)
        if (a[pos]==a[pos+1] && a[pos+1]==a[pos+2]) break;
    assert(pos<=n-2);
    ll lf=pos,rh=pos+2;
    while (rh<=n && !a[rh]) rh++;
    while (lf>=1 && !a[lf]) lf--;
    assert(rh<=n), assert(lf>=1);
    while (lf>=1){
        opt.push_back(lf+2);
        a[lf+1] = a[lf+2] = a[rh-1] = 1;
        opt.push_back(lf+1);
        a[lf] = a[lf+1] = a[lf+2] = 0;
        while (rh>=1 && a[rh-1]) rh--;
        while (lf>=1 && !a[lf]) lf--;
    }
}
void work(){
    ll i,j;
    read(n);
    scanf("%s",ch+1);
    fr(i,1,n) a[i] = ch[i]-'0';
    if (!check()){ printf("-1\n"); return ; }
    rev_flag = false, opt.clear();
    if (a[n]==a[n-1]){
        rev_flag = true;
        fr(i,1,n/2) swap(a[i],a[n-i+1]);
    }
    clr_work();
    if (a[1]==a[2]){
        if (a[1]==1){
            opt.push_back(1);
            a[1] = a[2] = 0;
        }
    }
    else {
        solve();
    }
    clr_work();
    if (a[3]==1){
        opt.push_back(1);
        a[1] = a[2] = 1;
        opt.push_back(2);
        a[1] = a[2] = a[3] = 0;
    }
    fr(i,4,n){
        if (!a[i]) continue;
        if (!a[i+1]){
            opt.push_back(i-2);
            a[i-2] = a[i-1] = 1;
            opt.push_back(i-1);
            a[i-2] = a[i-1] = a[i] = 0;
        }
        if (a[i] && a[i+1]){
            opt.push_back(2);
            a[1] = a[2] = a[i-1] = 1;
            opt.push_back(i);
            a[i-1] = a[i] = a[i+1] = 0;
            opt.push_back(1);
            a[1] = a[2] = 0;
        }
    }
    fr(i,1,n) assert(!a[i]);
    reverse(opt.begin(),opt.end());
    printf("%lld\n",(ll)opt.size());
    for (auto x:opt){
        if (rev_flag) printf("%lld ",n-x+1);
        else printf("%lld ",x);
    }
    putchar('\n');
}
int main(){
	// freopen("a.in","r",stdin);
//	freopen(".out","w",stdout);
    ll qt; read(qt);
    while (qt--) work();
    return 0;
}
//g++ a.cpp -o a -Wall -Wl,--stack=512000000 -std=c++11 -O2