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
    if(st[1] == '1') cout<<(n + 1) / 2<<endl;
    else cout<<n<<endl;
    return 0;
}
/*

答案为

7
1111000
0111100
0011110
0001111

11110000
01111000
00111100
00011110

4
1100
0110

我们要给每个位置唯一对应一个二进制数，同时这些二进制数连接成的矩阵每一行只有一个区间

11100000
00011110
00111000
01111111

最少 n / 2，则我们
*/