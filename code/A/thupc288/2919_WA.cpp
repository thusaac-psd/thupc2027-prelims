#include <iostream>
using namespace std;
string s, t;
int buck[27];
int main() {
    int T;
    cin >> T;
    while(T--) {
        cin >> s >> t;
        for(int i = 0; i <= 26; ++i) {
            buck[i] = 0;
        }
        for(int i = 0; i < s.length(); ++i) {
            ++buck[s[i] - 'a' + 1];
        }
        for(int i = 0; i < t.length(); ++i) {
            --buck[t[i] - 'a' + 1];
        }
        int flag = 1;
        for(int i = 1; i <= 26; ++i) {
            if(buck[i] % 2 == 1) {
                cout << 0;
                flag = false;
                break;
            }
        }
        if(flag) {
            cout << 1;
        }
    }
    return 0;
}
