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
const int N = 1e6 + 10;
int n , m;
string s;
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    cin >> n;
    int m = (n + 1 >> 1);
    cout << m << endl;
    f(i , 1 , m)cout << i << " " << i + m - 1 << endl;
    cin >> s;
    if(s[m-1] == '0'){
        int ans = 0;
        f(i , 0 , m - 1)ans += s[i] - '0';
        cout << (ans == 0 ? n : ans) << endl;
    }
    else {
        int ans = m * 2;
        f(i , 0 , m - 1)ans -= s[i] - '0';
        cout << ans << endl;
    }
}
/*
1 2
2 3

*/