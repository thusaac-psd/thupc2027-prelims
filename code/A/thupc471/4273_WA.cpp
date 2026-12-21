#include<bits/stdc++.h>
using namespace std;

int A[27], B[27];

int T;
string stra, strb;

int main() {
    cin >> T;
    for(int _ = 0; _ < T; _++) {
        cin >> stra >> strb;
        for(char x : stra) {
            A[x - 'a']++;
        }
        for(char x : strb) {
            B[x - 'a']++;
        }
        bool ans = 1;
        for(int i = 0; i < 26; i++) {
            if((A[i] - B[i]) % 2 != 0) {
                ans = 0;
            }
            A[i] = B[i] = 0;
        }
        cout << (ans ? "1" : "0") << '\n';
    }
    return 0;
}