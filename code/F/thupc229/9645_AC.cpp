#include<bits/stdc++.h>
#define int long long
#define f(i , l , r) for(int i = (l);i <= (r);++ i)
#define d(i , l , r) for(int i = (r);i >= (l);-- i)
#define pii pair<int,int>
#define pb push_back
#define fi first
#define sc second
#define lowbit(x) ((x)&-(x))
#define fre(x) freopen(x".in","r",stdin);freopen(x".out","w",stdout)
using namespace std;
namespace FastIO{
    char buf[1<<21],*p1=buf,*p2=buf;
#define getchar() (p1==p2&&(p1=buf,p2=(p1+fread(buf,1,1<<21,stdin)))==p1?EOF:*p1++)
    template<typename T>inline T read(){T x=0,w=0;char ch=getchar();while(ch<'0'||ch>'9') w|=(ch=='-'),ch=getchar();while('0'<=ch&&ch<='9') x=x*10+(ch^'0'),ch=getchar();return w?-x:x;}
    template<typename T>inline void write(T x){if(!x) return;write<T>(x/10),putchar((x%10)^'0');}
    template<typename T>inline void print(T x){if(x>0) write<T>(x);else if(x<0) putchar('-'),write<T>(-x);else putchar('0');}
    template<typename T>inline void print(T x,char en){print<T>(x),putchar(en);}
    inline string read(){static char bufc[1<<21];int len=0;char c=getchar();while(c==' '||c=='\n'||c=='\r') c=getchar();while(c!=' '&&c!='\n'&&c!='\r'&&c!=EOF) bufc[len++]=c,c=getchar();bufc[len]='\0';return string(bufc);}
};using namespace FastIO;
const int N = 1e6 + 10;
int n , a[N] , h;
pii st[N];
unordered_map<int,int>mp , t;
unordered_map<int,vector<int>>vec;
int solve(int u){
    int res = t[u];
    if(u % 2 == 0){
        int now = solve(u / 2);
        if(now <= -1e18)return -1e18;
        res += now;
    }
    st[++h] = {u , -mp[u] / 3};
    // cout << u << " " << res << " " << t[u] << "\n";
    if(mp[u] >= res)mp[u] -= res , res = 0;
    else res -= mp[u] , mp[u] = 0;
    if(u % 3 == 0)mp[u / 3] = (mp[u] + (res & 1)) * 3 , mp[u] = 0;
    else {
        if(mp[u] + (res & 1))return -1e18;
    }
    res += res & 1;
    // cout << u << " " << res << "\n";
    st[++h] = {u , res / 2};
    return res / 2;
}
void work(){
    n=read<int>();
    // cerr << "ok\n";
    h = 0 , t.clear() , mp.clear() , vec.clear();
    int sum = 0;
    f(i , 1 , n) a[i]=read<int>(), sum += a[i] , t[a[i]] ++ , vec[a[i]].pb(i);
    mp[sum] = 1;
    while(1){
        // cout << mp[sum] << "\n";
        if(solve(sum) <= -1e18)return putchar('N'),putchar('o'),putchar('\n') , void();
        if(sum % 3 != 0)break;
        sum /= 3;
    }
    sort(st + 1 , st + 1 + h);
    putchar('Y'),putchar('e'),putchar('s'),putchar('\n');
    // return ;
    int cnt = 0;
    f(i , 1 , h)cnt += abs(st[i].sc);
    print(cnt,'\n');
    f(i , 1 , h){
        int u = st[i].fi , c = st[i].sc;
        // cout << u << " " << c << "\n";
        if(c < 0){
            c = -c;
            f(j , 1 , c){
                print(3,' ');
                int id = 1e9;
                id = min(vec[u].back() , id) , print(vec[u].back(),' '),vec[u].pop_back();
                id = min(vec[u].back() , id) , print(vec[u].back(),' '),vec[u].pop_back();
                id = min(vec[u].back() , id) , print(vec[u].back(),' '),vec[u].pop_back();
                putchar('\n');
                vec[u*3].pb(id);
            }
        }
        else {
            f(j , 1 , c){
                print(2,' ');
                int id = 1e9;
                id = min(vec[u].back() , id) , print(vec[u].back(),' '),vec[u].pop_back();
                id = min(vec[u].back() , id) , print(vec[u].back(),' '),vec[u].pop_back();
                putchar('\n');
                vec[u*2].pb(id);
            }
        }
    }
}
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int T = read<int>();
    while(T --)work();
}