#include <bits/stdc++.h>
using namespace std;

int main() {
    int n; cin >> n;
    cout << (n + 1) / 2 << endl;
    if(n % 2 == 0) {
        for(int i = 1;i <= n / 2;i++)
            cout << i << " " << n / 2 + i - 1 << endl;
        string s; cin >> s; s = ' ' + s; int ans = n;
        for(int i = 1;i < (n / 2);i++) {
        	if(s[i] != s[i+1]) {
        		if(s[i] == '0' && s[i+1] == '1') {
        			//不在 (i, n/2+i-1) 里，在 (i+1, n/2+i) 里
					ans = n / 2 + i; break;	 
				} else {
					//在 (i, n/2+i-1) 里，不在 (i+1, n/2+i) 里
					ans = i; break;	
				}
			}
		} if(ans == n) { cout << (s[1] == '0' ? n : n / 2) << endl; } 
		else cout << ans << endl;
    } else {
        for(int i = 1;i <= n / 2;i++)
            cout << i << " " << n / 2 + i - 1 << endl;
        cout << n << " " << n << endl;
        string s; cin >> s; s = ' ' + s; int ans = n / 2;
        if(s[n / 2 + 1] == '1') return cout << n << endl, 0;
        for(int i = 1;i < (n / 2);i++) {
        	if(s[i] != s[i+1]) {
        		if(s[i] == '0' && s[i+1] == '1') {
        			//不在 (i, n/2+i-1) 里，在 (i+1, n/2+i) 里
					ans = n / 2 + i; break;	 
				} else {
					//在 (i, n/2+i-1) 里，不在 (i+1, n/2+i) 里
					ans = i; break;	
				}
			}
		} if(ans == (n / 2)) { cout << (s[1] == '0' ? n - 1 : n / 2) << endl; }
		else cout << ans << endl;
    }
    return 0;
}