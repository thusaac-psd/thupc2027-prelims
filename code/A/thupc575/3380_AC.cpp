#include<bits/stdc++.h>
using namespace std;
int cnt1[50], cnt2[50];
int main() {
    int t; scanf("%d", &t);
    while(t--) {
        string a, b; cin >> a >> b;
        for(int i = 0; i < 30; i++) {
            cnt1[i] = 0; cnt2[i] = 0;
        }
        for(int i = 0; i < a.size(); i++) cnt1[a[i] - 'a']++;
        for(int i = 0; i < b.size(); i++) cnt2[b[i] - 'a']++;
        int flag = 1;
        for(int i = 0; i < 26; i++) {
            if(cnt1[i] % 2 != cnt2[i] % 2) {
                flag = 0;
                break;
            }
        }
        printf("%d", flag);
    }
}