#include <iostream>
#include <cstring>
using namespace std;

void work() {
    static string a,b;
    cin >> a >> b;
    if((a.size() & 1) != (b.size() & 1)) {
        cout << '0';
        return ;
    }
    static int c[26],d[26];
    for(int i(0); i < 26; ++i) c[i] = d[i] = 0;
    for(char e : a) {
        ++c[e - 'a'];
    }
    for(char e : b) {
        ++d[e - 'a'];
    }
    for(int i(0); i < 26; ++i) if((c[i] - d[i]) % 2 == 1) {
        cout << '0';
        return ;
    }
    cout << "1";
}

int main() {

    int T; cin >> T;
    while(T--) work();

    return 0;
}