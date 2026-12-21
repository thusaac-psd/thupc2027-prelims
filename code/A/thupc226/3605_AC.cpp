/*
长度为 2 的段可以任意转化或删空
可以交换顺序ab->aaba->ba
*/
#include<bits/stdc++.h>
using namespace std;
void run() {
    string a, b;
    cin >> a >> b;
    int cnt[26] = {0};
    for (auto c : a) cnt[c - 'a']++;
    for (auto c : b) cnt[c - 'a']--;
    for (int i = 0; i < 26; ++i) 
        if (cnt[i] % 2 != 0) {
            cout << "0";
            return;
        }
    cout << "1";
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int T;
    cin >> T;
    while (T--) run();
    return 0;
}