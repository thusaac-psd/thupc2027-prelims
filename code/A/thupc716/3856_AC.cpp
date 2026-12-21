#include<bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--){
        string a, b;
        cin >> a >> b;
        vector<int> A(26, 0), B(26, 0);
        for(char c: a){
            A[c-'a']++;
        }
        for(char c: b){
            B[c-'a']++;
        }
        int flag = 1;
        for(int i = 0; i < 26; i++){
            if(A[i] % 2 != B[i] % 2) {
                flag = 0;
                break;
            }
        }
        if(flag) cout << 1;
        else cout << 0;
    }
    cout << '\n';
    return 0;
}
