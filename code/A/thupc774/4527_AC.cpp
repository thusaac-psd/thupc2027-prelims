#include<bits/stdc++.h>
using namespace std;
int main() {
    // a0 b0
    // a0 b1 b0 b1
    // a0 b1 a2 b0 a2 b1
    // b1 b0 a2 b1
    // b1 a2
    int t;
    cin >> t;
    string ans;
    while (t--) {
        string s, t;
        cin >> s >> t;
        vector<int> nums(30);
        for (int i = 0; i < s.length(); i++) {
            nums[s[i] - 'a']++;
        }
        for (int i = 0; i < t.length(); i++) {
            nums[t[i] - 'a']++;
        }
        int temp = 1;
        for (int i = 0; i < 30; i++) {
            if (nums[i] % 2) {
                temp = 0;
                break;
            }
        }
        ans += (char)(temp + '0');
    }
    cout << ans << endl;
    return 0;
}