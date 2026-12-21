#include <bits/stdc++.h>
#include <bits/extc++.h>
using namespace std;
using namespace __gnu_pbds;
#define pb push_back
#define rep(i,x,y) for(register int i=x;i<=y;i++)
#define rep1(i,x,y) for(register int i=x;i>=y;--i)
#define int long long
#define il inline
template<class T> il void in(T &x) {
    x = 0; char ch = getchar();
    int f = 1;
    while (ch < '0' || ch > '9') {if(ch=='-') f = -1; ch = getchar(); }
    while (ch >= '0' && ch <= '9') { x = (x << 3) + (x << 1) + (ch ^ 48); ch = getchar(); }
    x *= f;
}
int T=1;
int n;
const int N=2e5+10;
int a[N];
int sum;
map<int,vector<int>>mp;
void solve() {
    mp.clear();
    in(n);
    sum=0;
    rep(i,1,n) in(a[i]),sum+=a[i];
    rep(i,1,n) mp[a[i]].pb(i);
    vector<array<int,4>>ans;
    while(mp.size()) {
        auto it=mp.begin();
        int val=it->first;
        vector<int>v=it->second;
        mp.erase(it);
        if(val==sum) {
            break;
        }
        int cnt=v.size();
        if(cnt<2) {
            puts("No");
            return;
        }
        int f1=(sum%(val*2)),f2=(sum%(val*3));
        if(f1&&f2) {
            puts("No");
            return;
        }
        int ct0=0,ct1=0;
        if(f1) {
            if(cnt%3) {
                cout<<"No\n";
                return;
            }else {
                ct1=cnt/3;
            }
        }else if(f2) {
            if(cnt%2) {
                cout<<"No\n";
                return;
            }else ct0=cnt/2;
        }else {
            if(cnt%2) {
                cnt-=3;
                ct0=cnt/2;
                ct1=1;
            }else {
                ct0=cnt/2;
            }
        }
        while(ct0--) {
            int x=v.back();
            v.pop_back();
            int y=v.back();
            v.pop_back();
            ans.pb({2,x,y});
            mp[val*2].pb(min(x,y));
        }
        while(ct1--) {
            int x=v.back();
            v.pop_back();
            int y=v.back();
            v.pop_back();
            int z=v.back();
            v.pop_back();
            ans.pb({3,x,y,z});
            mp[val*3].pb(min({x,y,z}));
        }
    }
    puts("Yes");
    printf("%lld\n",ans.size());
    for(auto to:ans) {
        if(to[0]==2) {
            printf("%lld %lld %lld\n",to[0],to[1],to[2]);
        }else{
            printf("%lld %lld %lld %lld\n",to[0],to[1],to[2],to[3]);
        }
    }
}
signed main() {
    in(T);
    while(T--) {
        solve();
    }
    return false;
}