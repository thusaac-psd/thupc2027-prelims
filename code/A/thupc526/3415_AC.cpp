#include <iostream>
using namespace std;

int T;
string a, b;
int c[26], d[26];

int main() {

    cin >> T;
    while(T--) {
        cin >> a >> b;
        for(int i = 0; i < 26; i++) c[i] = d[i] = 0;
        for(char i : a) c[i - 'a']++;
        for(char i : b) d[i - 'a']++;
        bool flag = true;
        for(int i = 0; i < 26; i++) if((c[i] & 1) != (d[i] & 1)) flag = false;
        cout << flag;
    }
    cout << '\n';

    return 0;
}
