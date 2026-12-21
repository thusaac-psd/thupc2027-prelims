#include <bits/stdc++.h>
#define ll long long
using namespace std;
const int N = 27;
//const int MOD = 
int n,m,a[N],ans;
string A,B;
void solve(){
    cin >> A >> B;
    memset(a,0,sizeof(a));
    for(char i:A){
        int t = i-'a'+1;
        a[t]++;
    }
    for(char i:B){
        int t = i-'a'+1;
        a[t]--;
    }
    for(int i=1;i<=26;i++){
        if(a[i]%2){
            cout << 0;
            return;
        }
    }
    cout << 1;

}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0),cout.tie(0);
    int T;
    cin >> T;
    while(T--)solve();
    return 0;
}