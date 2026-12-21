#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
const int N = 2e6+10;
char a[N],b[N];
int n,m,ca[30],cb[30];
void solve(){
    cin >> a+1;
    cin >> b+1;
    n = strlen(a+1),m = strlen(b+1);
    for(int i=0;i<26;i++) ca[i] = cb[i] = 0;
    for(int i=1;i<=n;i++) ca[a[i]-'a']++;
    for(int i=1;i<=m;i++) cb[b[i]-'a']++;
    for(int i=0;i<26;i++){
        int chk = (ca[i]&1)^(cb[i]&1);
        if(chk) {
            cout << 0;
            return ;
        }
    }
    cout << 1;
}
int main(){
    cin.tie(0),cout.tie(0);
    ios::sync_with_stdio(0);
    int T = 1;
    cin >> T;
    while(T--) solve();
    return 0;
}