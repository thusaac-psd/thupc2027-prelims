#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N = 2e5 + 31;

int n,m;
string s;

int main(){
    cin >> n; m = (n - 1) / 2 + 1;
    cout << m << endl;
    for(int i = 1;i <= m;i++)
        cout << i << ' ' << i + m - 1 << endl;
    cin >> s;
    for(int i = 0;i < m - 1;i++)
        if(s[i] == '0' && s[i + 1] == '1'){
            cout << (i + m + 1) << endl;
            return 0;
        }
    for(int i = 0;i < m - 1;i++)
        if(s[i] == '1' && s[i + 1] == '0'){
            cout << (i + 1) << endl;
            return 0;
        }
    if(s[0] == '0')
        cout << n << endl;
    else
        cout << m << endl;
}