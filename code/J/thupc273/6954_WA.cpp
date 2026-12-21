#include <bits/stdc++.h>
using namespace std;
#define int long long
#define rep(i,a,b,...) for(int i = (a),##__VA_ARGS__;i <= (b);i ++)
#define per(i,a,b,...) for(int i = (a),##__VA_ARGS__;i >= (b);i --)
#define pii pair<int,int>
#define fi first
#define se second
#define all(x) x.begin(),x.end()
#define vi vector<int>
#define len(x) ((int)(x.size()))
#define pb push_back
const int N=5e5+5,mod=992844353,INF=1e18;
int n,dp[N],fr[N],cs[N],cz[N]; string s,ss; vi ans;
void gx(int j,int i,int x) { 
    if(dp[j]) {
        dp[i]|=dp[j];
        if(cs[i]>cs[j]+x) cs[i]=cs[j]+x,fr[i]=j;
    }
}
string hd(int l,int r) {
    if(l<=0) return "gm";
    string ret="";
    rep(i,l,r) ret+=s[i];
    return ret;
}
bool pb() {
    rep(i,1,n) dp[i]=0,cs[i]=INF; dp[0]=1,cs[0]=0;
    rep(i,1,n) {
        if(s[i]=='0') gx(i-1,i,0);
        if(s[i]=='1'&&i<n-1) gx(i-1,i,2);
        if(i==2&&hd(1,2)=="11") gx(0,2,1);
        if(i==n-1&&hd(n-1,n)=="11") gx(n-2,n,1);
        if(hd(i-2,i)=="111") gx(i-3,i,1);
        if(hd(i-3,i)=="1100"&&i<n-1) gx(i-4,i,4);
        if(hd(i-3,i)=="1100"&&i==n-1) gx(i-4,i,3);
        if(hd(i-4,i)=="11010"&&i<n) gx(i-5,i,5);
        if(hd(i-4,i)=="11011"&&i+1<n) gx(i-5,i,5);
        if(hd(i-4,i)=="11011"&&i==n) gx(i-5,i,4);
    }
    if(dp[n]&&cs[n]<=n-1) return 1;
    return 0;
}
void Pb(vi ad) {per(i,len(ad)-1,0) ans.pb(ad[i]);}
bool Sol() {
    s=" "+ss,ans.clear();
    if(!pb()) return 0;
    int i=n;
    while(i!=0) {
        string l=hd(fr[i]+1,i);
        if(l=="11"&&i==2) Pb({1});
        if(l=="11"&&i==n) Pb({n});
        if(l=="0") ;
        if(l=="1") Pb({i+1,i+2});
        if(l=="111") Pb({i-1});
        if(l=="1100"&&i==n-1) Pb({i-2,i+1,i});
        if(l=="1100"&&i!=n-1) Pb({i-2,i+1,i+2,i});
        if(l=="11010") Pb({i-3,i,i-1,i,i+1});
        if(l=="11011"&&i!=n-1) Pb({i-3,i,i-1,i,i+2});
        if(l=="11011"&&i!=n) Pb({i-3,i,i-1,i});
        i=fr[i];
    }
    reverse(all(ans));
    return 1;
}
void Solve(int Ti=0) {
    cin >> n >> ss;
    if(Sol()) {
        cout << len(ans) << "\n";
        for(int x:ans) cout << x << " ";
        cout << "\n";
        return ;
    }
    reverse(all(ss));
    if(Sol()) {
        cout << len(ans) << "\n";
        for(int x:ans) cout << n-x+1 << " ";
        cout << "\n";
    }
    else cout << "-1\n";
	return ;
}
signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int dc=1,T=1;
	if(dc) cin >> T;
	rep(i,1,T) Solve(i);
	return 0;
}
