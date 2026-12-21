#include<bits/stdc++.h>
#define rep(i, l, r) for (int i=l, _=r; i<=_; i++)
#define per(i, l, r) for (int i=l, _=r; i>=_; i--)
#define ll long long
using namespace std;
const int M=2e5+5, N=100;
ll a[M];
int p[M], q[M], mx, my;
int r[N][N], u[N][N], cnt[N][N];
vector <int> ac[N][N];
vector <int> ans[M*20];
int tot;
ll gcd(ll x, ll y) {return !y?x:gcd(y, x%y);}
void solve() {
    int n; cin>>n;
    rep(i, 1, n) p[i]=q[i]=0;
    rep(i, 0, mx) rep(j, 0, my) cnt[i][j]=r[i][j]=u[i][j]=0, ac[i][j].clear();
    mx=0, my=0;
    rep(i, 1, tot) ans[i].clear(); tot=0;
    rep(i, 1, n) cin>>a[i];
    ll g=a[1];
    rep(i, 2, n) g=gcd(g, a[i]);
    ll sum=0;
    rep(i, 1, n) a[i]/=g, sum+=a[i];
    while (sum%2==0) mx++, sum/=2;
    while (sum%3==0) my++, sum/=3;
    
    if (sum>1) {cout<<"No\n"; return;}
    rep(i, 1, n) {
        sum+=a[i];
        while (a[i]%2==0) p[i]++, a[i]/=2;
        while (a[i]%3==0) q[i]++, a[i]/=3;
        if (p[i]>mx||q[i]>my) {cout<<"No\n"; return;}
        cnt[p[i]][q[i]]++;
        ac[p[i]][q[i]].push_back(i);
        if (a[i]>1) {cout<<"No\n"; return;}
    }
    
    // rep(i, 1, n) cout<<p[i]<<" "<<q[i]<<endl;
    per(i, mx, 1) {
        rep(j, 0, my-1) {
            if (cnt[i][j]<0) r[i-1][j]=-cnt[i][j];
            else r[i-1][j]=(3-cnt[i][j]%3)%3;
            cnt[i-1][j]-=2*r[i-1][j];
            u[i][j]=(cnt[i][j]+r[i-1][j])/3;
            cnt[i][j+1]+=u[i][j];
        }
    }
    rep(j, 0, my-1) {
        if (cnt[0][j]<0||cnt[0][j]%3) {cout<<"No\n"; return;}
        u[0][j]=cnt[0][j]/3;
        cnt[0][j+1]+=u[0][j];
    }
    rep(i, 0, mx-1) {
        if (cnt[i][my]<0||cnt[i][my]%2) {cout<<"No\n"; return;}
        r[i][my]=cnt[i][my]/2;
        cnt[i+1][my]+=r[i][my];
    }
    // rep(i, 0, mx) rep(j, 0, my) cout<<u[i][j]<<" \n"[j==my];
    // rep(i, 0, mx) rep(j, 0, my) cout<<r[i][j]<<" \n"[j==my];
    // cout<<endl;
    cout<<"Yes\n";
    rep(i, 0, mx) rep(j, 0, my) {
        sort(ac[i][j].begin(), ac[i][j].end());
        int cur=0;
        while (u[i][j]) {
            ans[++tot].push_back(3);
            rep(t, 0, 2) ans[tot].push_back(ac[i][j][cur+t]);
            ac[i][j+1].push_back(ac[i][j][cur]);
            cur+=3;
            u[i][j]--;
        }
        while (r[i][j]) {
            ans[++tot].push_back(2);
            rep(t, 0, 1) ans[tot].push_back(ac[i][j][cur+t]);
            ac[i+1][j].push_back(ac[i][j][cur]);
            cur+=2;
            r[i][j]--;
        }
    }
    cout<<tot<<endl;
    rep(i, 1, tot) {
        for (int x:ans[i]) cout<<x<<" "; cout<<endl;
    }
}
int main() {
    ios::sync_with_stdio(0);cin.tie(0); cout.tie(0);
    int T; cin>>T;
    while (T--) {
        solve();
    }
}