#include <bits/stdc++.h>
#define ll long long
#define pi pair<int, int>

using namespace std;

int T, cnta[27], cntb[27];
string A, B;

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
    //freopen(".in", "r", stdin);
    //freopen(".out", "w", stdout);
    
    cin >> T;
    while(T--) {
        cin >> A >> B;
        int la = A.length(), lb = B.length();
        memset(cnta, 0, sizeof(cnta));
        memset(cntb, 0, sizeof(cntb));
        for(int i = 0; i < la; ++i) ++cnta[A[i] - 'a'];
        for(int i = 0; i < lb; ++i) ++cntb[B[i] - 'a'];
        bool flag = 0;
        for(int i = 0; i < 26; ++i) {
            if((cnta[i] & 1) ^ (cntb[i] & 1)) {
                cout << 0;
                flag = 1;
                break;
            }
        }
        if(!flag) cout << 1;
    }
    
    return 0;
}
