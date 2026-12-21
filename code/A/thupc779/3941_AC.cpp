#include <iostream>
using namespace std;

const int mx = 30;
bool cnt[mx];

int main(){
    ios :: sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while(t--){
        string s, t;
        cin >> s >> t;
        for(auto &k : s) cnt[k - 'a'] ^= 1;
        for(auto &k : t) cnt[k - 'a'] ^= 1;
        bool fg = true;
        for(int i = 0; i <= 26; ++i){
            if(cnt[i]) fg = false;
            cnt[i] = false;
        }
        if(fg == true) cout << 1;
        else cout << 0;
    }
}