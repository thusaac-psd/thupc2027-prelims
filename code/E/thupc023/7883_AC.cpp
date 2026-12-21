#include<bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n, m, l[N], r[N], a[N];
int main(){
    cin >> n;
    m = (n + 1) / 2;
    int p = n / 2;
    if(n & 1)p++;
    cout << p << endl;
    for(int i = 1;i <= p;i++){
        l[i] = i, r[i] = i + m - 1;
        cout << l[i] << " " << r[i] << endl;
    }
    string s;
    cin >> s;
    for(int i = 1;i <= p;i++){
        a[i] = s[i - 1] - '0';
    }
    a[++p] = (a[1] ^ 1), l[p] = r[1] + 1, r[p] = n;
    int L = 1;
    for(int i = 1;i <= p;i++){
        if(a[i]){
            L = max(L, l[i]); 
        }else{
            if(L >= l[i])L = max(L, r[i] + 1);
        }
        // cerr << i << " " << L << "\n";
    }
    cout << L << endl;
}