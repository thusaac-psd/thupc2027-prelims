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
string s;
string t;
int cnt[26];
void work(){
    cin >> s >> t;
    f(i , 0 , 25)cnt[i] = 0;
    f(i , 0 , (int)(s.size() - 1))cnt[s[i]-'a'] ++;
    f(i , 0 , (int)(t.size() - 1))cnt[t[i]-'a'] ++;
    f(i , 0 , 25)if(cnt[i] & 1)return cout << 0 , void();
    cout << 1;
}
signed main(){
    ios_base::sync_with_stdio(0);
    cin.tie(0) , cout.tie(0);
    int T = 1;cin >> T;
    while(T --)work();
}