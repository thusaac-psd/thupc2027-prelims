#include <bits/stdc++.h>
using namespace std;
int cnt[128];
void input(int val){
    string s;
    cin >> s;
    for (auto c: s) cnt[c] += val;
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int T;
    cin >> T;
    while (T--){
        for (int i = 0; i < 128; i++) cnt[i] = 0;
        input(1);
        input(-1);
        bool flag = true;
        for (int i = 0; i < 128; i++) flag &= cnt[i] % 2 == 0;
        cout << flag;
    }
    return 0;
}