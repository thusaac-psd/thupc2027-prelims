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
int n; string s; vi ans;
bool Sol(string s,bool c) {
    s=" "+s+"0",ans.clear(); int i=1;
    while(i<=n) {
        if(c&&i==1&&s[1]=='1'&&s[2]=='1') i=3,ans.pb(1);
        if(i==n-1&&s[n-1]=='1'&&s[n]=='1') i=n+1,ans.pb(n);
        else if(s[i]=='0') i++;
        else if(s[i]=='1'&&s[i+1]=='0') {
            if(i+2>n) return 0;
            ans.pb(i+1),ans.pb(i+2);
            i+=2;
        } else if(i+2>n) return 0;
        else if(s[i+2]=='1') ans.pb(i+1),i+=3;
        else if(s[i+3]=='0') {
            if(i+4>n) return 0;
            ans.pb(i+1),ans.pb(i+4);
            if(i+5<=n) ans.pb(i+5);
            ans.pb(i+3),i+=4;
        } else if(i+5>n) return 0;
        else if(s[i+4]=='0') {
            ans.pb(i+1),ans.pb(i+4),ans.pb(i+3),ans.pb(i+4);
            ans.pb(i+5),i+=5;
        } else {
            ans.pb(i+1),ans.pb(i+4),ans.pb(i+3),ans.pb(i+4);
            if(i+6>n) return 0;
            ans.pb(i+6),i+=5;
        }
    }
    return 1;
}
void Solve(int Ti=0) {
    cin >> n >> s;
    if(Sol(s,0)||Sol(s,1)) {
        cout << len(ans) << "\n";
        for(int x:ans) cout << x << " ";
        cout << "\n";
        return ;
    }
    reverse(all(s));
    if(Sol(s,0)||Sol(s,1)) {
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
