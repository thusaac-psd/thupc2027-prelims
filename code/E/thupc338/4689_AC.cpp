#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define i28 __int128
#define ull unsigned long long
#define pii pair<int,int>
#define pll pair<long long,long long>
#define fir first
#define INF (1e15)
#define sec second
#define pb push_back
#define eb emplace_back

const int N=1e5+9,M=3.6e6+9;
const int base=251,MOD=1e9+7;
const double eps=1e-9;
inline void chkmax(int &x,int y){x=x<y?y:x;}
inline void chkmin(int &x,int y){x=x<y?x:y;}
inline void chkmax(ll &x,ll y){x=x<y?y:x;}
inline void chkmin(ll &x,ll y){x=x<y?x:y;}
inline int lowbit(int x){return x&(-x);}
int qpow(int a,int b,int p){
    int ret=1;
    while(b){
        if(b&1) ret=1ll*ret*a%p;
        a=1ll*a*a%p;
        b>>=1;
    }
    return ret;
}

int n,d[N];
vector<pii > Q;
int get(int L,int R){
    if(R-L+1==2) return L;
    int mid=L+R>>1;
    if((mid-L+1)&1) return mid-1;
    return mid;
}
int dfs(int L,int R){
    if(R-L+1==2) return L;
    int mid=get(L,R);
    int x=dfs(L,mid),y=dfs(mid+1,R);
    Q.pb({x+1,y});
    return mid;
}
void Mian(int TestCase){
    cin>>n; if(n&1) ++n;
    Q.pb({1,get(1,n)}); dfs(1,n);
    cout<<Q.size()<<'\n';
    for(auto T:Q) cout<<T.fir<<' '<<T.sec<<endl;
    string s; cin>>s;
    int cnt=0;
    for(int i=0;i<s.size();++i){ auto T=Q[i];
        if(s[i]=='1') d[T.fir]++,d[T.sec+1]--,++cnt;
        if(s[i]=='0') d[T.fir]--,d[T.sec+1]++;
    }
    for(int i=1;i<=n;++i) d[i]+=d[i-1];
    for(int i=1;i<=n;++i) if(d[i]==cnt) return cout<<i<<endl,void();
}
void Mianclr(){

}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0); cout.tie(0);

    //freopen("recall.in","r",stdin);
    //freopen("recall.out","w",stdout);

    int c=0,T=1; //cin>>T;
    while(T--){
		Mian(c);
		Mianclr();
	}
}
