#include <iostream>
using namespace std;
int n;
string s;
int main() {
    cin >> n;
    cout << (n + 1) / 2 << endl; cout.flush();
    if(n % 2 == 1) {
        int L = (n + 1) / 2;
        for(int i = 1; i <= L; ++i) {
            cout << i << " " << i + L - 1 << endl; cout.flush();
        }
        cin >> s;
        int j = 0;
        for(int i = 0; i <= L - 1; ++i) {
            if(s[i] == '1') {
                j = i;
                break;
            }
        }
        ++j;
        if(j >= 2) {
            cout << j + L - 1 << endl; cout.flush();
        }
        else {
            for(int i = L - 1; i >= 0; --i) {
                if(s[i] == '1') {
                    j = i;
                    break;
                }
            }
            ++j;
            cout << j - L + 1 << endl; cout.flush();
        }
    }
    else {
        int L = n / 2;
        for(int i = 1; i <= L; ++i) {
            cout << i << " " << i + L - 1 << endl; cout.flush();
        }
        cin >> s;
        int j = -1;
        for(int i = 0; i <= L - 1; ++i) {
            if(s[i] == '1') {
                j = i;
                break;
            }
        }
        ++j;
        if(j == 0) {
            cout << n << endl; cout.flush();
        }
        else if(j >= 2) {
            cout << j + L - 1 << endl; cout.flush();
        }
        else {
            for(int i = L - 1; i >= 0; --i) {
                if(s[i] == '1') {
                    j = i;
                    break;
                }
            }
            ++j;
            cout << j - L + 1 << endl; cout.flush();
        }
    }
    return 0;
}
