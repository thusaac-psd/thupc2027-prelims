#include <iostream>
#include <cstring>
using namespace std;

string a,b;
int c[26],d[26];
void work() {
    cin >> a >> b;
    for(int i(0); i < 26; ++i) c[i] = d[i] = 0;
    for(char e : a) {
        ++c[e - 'a'];
    }
    for(char e : b) {
        ++d[e - 'a'];
    }
    for(int i(0); i < 26; ++i) if((c[i] & 1) != (d[i] & 1)) {
        cout << '0';
        return ;
    }
    cout << "1";
}

int main() {

    ios::sync_with_stdio(0); cin.tie(0); cout.tie(0);

    int T; cin >> T;
    while(T--) work();

    return 0;
}