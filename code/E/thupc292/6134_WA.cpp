#include <bits/stdc++.h>
#define int long long
using namespace std;
signed main(){
    int l = 1;
    int r;
    cin >> r;
    int logg = log2(r) + 1;
    cout << logg << '\n';
    cout.flush();
    while(l < r){
        int mid = l + (r - l) / 2;
//        cout << 1 << '\n';
        cout << l << ' ' << mid << '\n';
        cout.flush();
        bool flag;
        cin >> flag;
        if(flag == true){
            r = mid;
        }else{
            l = mid + 1;
        }
    }
    cout << l;
}