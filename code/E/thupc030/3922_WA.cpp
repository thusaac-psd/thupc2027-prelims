#include <bits/stdc++.h>
using namespace std;
int n;
char a[100005];
signed main(){
    cin >> n;
    cout << n - 1 << endl;
    for (int i = 1; i < n; i++){
        cout << i << ' ' << i + 1 << endl;
    }
    for (int i = 1; i < n; i++){
        cin >> a[i];
    }
    for (int i = 1; i + 1 < n; i++){
        if (a[i] == '1' && a[i + 1] == '1'){
            cout << i + 1 << endl;
            return 0;
        }
    }
    if (a[1] == '1') cout << 1 << endl;
    else cout << n << endl;
    return 0;
}
