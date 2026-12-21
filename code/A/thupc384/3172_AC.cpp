#include <bits/stdc++.h>
using namespace std;
int main(){
    int t,x;
    string a,b;
    ios::sync_with_stdio(0);
    cin.tie(0);
    cin >> t;
    while(t--){
        cin >> a >> b;
        x = 0;
        for (char c: a) x^=1<<(c-'a');
        for (char c: b) x^=1<<(c-'a');
        cout<<(x==0);
    }
    cout<<'\n';
    return 0;
}