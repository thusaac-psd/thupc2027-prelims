#include<cmath>
#include<cstdio>
#include<cstring>
#include<iostream>
#include<algorithm>
#include<ctime>
#include<vector>
#define mp make_pair
#define chkmax(a , b) a = max(a , b)
#define chkmin(a , b) a = min(a , b)
#define fo(i , x , y) for(int i = (x) ; i <= (y) ; i++)
#define go(i , x , y) for(int i = (x) ; i >= (y) ; i--)
#define local
#ifdef local
#define debug(x) cerr << #x" : " << x << ", "
#define debugn(x) cerr << #x" : " << x << "\n"
#define debugarr(a , n) cerr << #a" :\n"; fo(i , 1 , n) cerr << a[i] << " "; cerr << "\n"
#define debugs(s) cerr << s
#else
#define debug(x) "n-buna bless me."
#define debugn(x) "Nayutan bless me."
#define debugarr(a , n) "wowaka bless me."
#define debugs(s) "Deco*27 bless me."
#endif
using namespace std;
string s , ans;
int num[30];
void solve(){
    fo(i , 1 , 26) num[i] = 0;
    cin >> s;
    for(char c : s){
        num[c - 'a' + 1]++;
    }
    cin >> s;
    for(char c : s){
        num[c - 'a' + 1]--;
    }
    fo(i , 1 , 26){
        if(abs(num[i]) % 2 == 1){
            ans += "0";
            return;
        }
    }
    ans += "1";
}
int main(){
    ios :: sync_with_stdio(0) , cin.tie(0) , cout.tie(0);
    // freopen(".in" , "r" , stdin);
    // freopen(".out" , "w" , stdout);
    #ifdef local
    clock_t starttime = clock();
    #endif
    int T = 1;
    cin >> T;
    while(T--) solve();
    cout << ans << "\n";
    #ifdef local
    clock_t endtime = clock();
    double elapsed = (double)(endtime - starttime) / CLOCKS_PER_SEC;
    debugn(elapsed);
    #endif
}