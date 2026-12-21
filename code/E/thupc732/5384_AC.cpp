#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int n, m, mx;
struct Range{
    int l, r;
}a[N];
signed main(){
    cin>> n;
    m = (n + 1) / 2;
    cout<< m<< endl;
    for(int i = 1;i <= m;i++){
        int l = i, r = l + m - 1;
        a[i] = {l, r};
        cout<< l<< ' '<< r<< endl;
    }
    string s;
    cin>> s;
    if(s[0] == '1'){
        for(int i = 0;i < m;i++){
            if(s[i] == '0'){
                break;
            }else mx = i + 1;
        }
        cout<< mx<< endl;
    }else{
        mx = n;
        for(int i = m - 1;i >= 0;i--){
            if(s[i] == '0'){
                break;
            }else mx = i + m;
        }
        cout<< mx<< endl;
    }
    return 0;
}