#include<bits/stdc++.h>
#include<ext/pb_ds/assoc_container.hpp>
#include<ext/pb_ds/hash_policy.hpp>
#include<ext/pb_ds/tree_policy.hpp>
#include<ext/rope>

using namespace std;
using namespace __gnu_cxx;
using namespace __gnu_pbds;

using LL = long long;
using ULL = unsigned long long;

mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());

int n;

int main(){
    cin>>n;
    cout<<(n + 1) / 2<<endl;
    for(int i = 1; i <= (n + 1) / 2; i ++) cout<<i<<' '<<i + (n + 1) / 2 - 1<<endl;
    string st; cin>>st; st = "-" + st;
    for(int i = 2; i <= (n + 1) / 2; i ++) {
        if(st[i] == '1' && st[i - 1] == '0') {
            cout<<i + (n + 1) / 2 - 1<<endl;
            return 0;
        }
        if(st[i] == '0' && st[i - 1] == '1'){
            cout<<i - 1<<endl;
            return 0;
        } 
    }
    cout<<(n + 1) / 2<<endl;
    return 0;
}