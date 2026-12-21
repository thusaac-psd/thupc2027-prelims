#include <bits/stdc++.h>
#define rg register
#define il inline
using namespace std;
using ui = unsigned;
using ull = unsigned long long;
using ll = long long;
using ld = long double;
namespace myspace{
    signed main(){
        int n;
        cin >> n;
        int del = (n+1)/2;

        cout << del << endl;
        for(int i = 1;i<=del;i++){
            cout << i << ' ' << i+del-1 << endl;
        }
        char c,lst = '-';
        int is0=0,is1=0;
        int ans = n;
        for(int i = 1;i<=del;i++){
            cin >> c;
            if(c == '0') is0 = 1;
            if(c == '1') is1 = 1;
            if(c == '0' && lst == '1' && ans == n){
                ans = i-1;
            }
            if(c == '1' && lst == '0' && ans == n){
                ans = i+del-1;
            }
            lst = c;
        }
        if(is1 == 0) ans = n;
        if(is0 == 0) ans = del;
        cout << ans << endl;
 		return 0;
    }
}
signed main(){
        myspace::main();
        return 0;
}
