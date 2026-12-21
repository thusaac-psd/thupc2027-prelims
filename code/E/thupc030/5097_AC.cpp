#include <bits/stdc++.h>
using namespace std;
int n;
char a[100005];
int l[100005], r[100005], cnt = 1;
int d[100005];
signed main(){
    cin >> n;
    if (n == 2){
        cout << 1 << endl;
        cout << 1 << ' ' << 1 << endl;
        int x;
        cin >> x;
        if (x) cout << 1 << endl;
        else cout << 2 << endl;
        return 0;
    }
    if (n & 1) l[1] = r[1] = 1;
    else l[1] = 1, r[1] = 2;
    for (int i = (n % 2 == 1 ? 1 : 2); i < n; i += 2){
        cnt++;
        l[cnt] = i;
        if (i == n - 2) r[cnt] = i + 1;
        else r[cnt] = i + 2;
    }
    cout << cnt << endl;
    cout.flush();
    for (int i = 1; i <= cnt; i++){
        cout << l[i] << ' ' << r[i] << endl;
        cout.flush();
    }
    for (int i = 1; i <= cnt; i++){
        cin >> a[i];
        if (a[i] == '1'){
            d[1]++, d[l[i]]--;
            d[r[i] + 1]++, d[n + 1]--;
        }else{
            d[l[i]]++, d[r[i] + 1]--;
        }
    }
    for (int i = 1; i <= n; i++){
        d[i] += d[i - 1];
        if (!d[i]){
            cout << i << endl;
            cout.flush();
        }
    }
    return 0;
}
