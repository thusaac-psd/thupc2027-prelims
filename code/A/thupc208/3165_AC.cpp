#include<bits/stdc++.h>
using namespace std ;
#define int long long
int a[26] ;
void solve() {
    string s , t ;
    cin >> s >> t ;
    memset(a , 0 ,sizeof a) ;
    for(char c : s ) a[c - 'a'] ^= 1 ;
    for(char c : t ) a[c - 'a'] ^= 1 ;
    for(int i = 0 ; i < 26 ; i ++ ) {if(a[i] & 1) {cout << "0" ; return ; }}
    cout << 1; 
}
signed main() {
    ios::sync_with_stdio(0), cin.tie(0) , cout.tie(0) ;
    int T ;
    cin >> T ;
    while(T -- ) solve() ;
    return 0; 
}