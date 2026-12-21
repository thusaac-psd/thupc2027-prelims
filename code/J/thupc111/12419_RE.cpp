#include <bits/stdc++.h>
#include <cassert>
using namespace std;
const int MAXN = 300005;
char str[MAXN];
int main() {
    int t; scanf("%d", &t); while (t--) {
        int n; scanf("%d", &n);
        scanf("%s", str + 1); vector<int> ans;
        int state = 0;
        bool Rev = 0;
        if (str[1] != str[2] && str[n - 1] != str[n]) {
            int p = 0; for (int i = 1; i + 2 <= n; i++) {
                if (str[i] == str[i + 1] && str[i + 1] == str[i + 2]) p = i;
            }
            if (p == 0) {puts("-1"); continue;}
            int la = p; while (la > 1 && str[la - 1] == str[la]) la--;
            while (p != n - 2) {
              if (p == n - 3 && str[p] == '0' && str[n] == '1') {
                state = 1; goto SSSS;
              }
        //       printf("? %d %d\n",  la, p);
        // puts("!"); for (int x : ans) printf("! %d\n",  x);
                if (p == n - 3 || str[p + 3] != str[p + 4]) {
                    str[p + 1] ^= 1; str[p + 2] ^= 1; str[la] ^= 1;
                    ans.push_back(p + 1); la++; p++;
                }
                else {
                    str[p + 2] ^= 1; str[la] ^= 1; str[la + 1] ^= 1;
                    ans.push_back(la + 1); la += 2; p += 2;
                }
            }
        }
        if (str[n] != str[n - 1]) reverse(str + 1, str + 1 + n), Rev = 1;
        assert(str[n] == str[n - 1]);
        if (str[n] == '1') {
          state = 1; while (state < n && str[n - state] == '1') state++;
          while (state >= 3) {
            str[n - state + 1] ^= 1;
            str[n - state + 2] ^= 1;
            str[n - state + 3] ^= 1;
            ans.push_back(n - state + 2); state -= 3;
          }
        }
        else {
            if (str[n - 2] == '1') {
                if (n >= 5 && str[n - 3] == '1' && str[n - 4] == '1') {
                  str[n - 4] ^= 1;
                  str[n - 3] ^= 1;
                  str[n - 2] ^= 1; ans.push_back(n - 3);
                } else {
                str[n - 1] ^= 1; str[n] ^= 1;
                ans.push_back(n);
                if (n == 3 || str[n - 3] == '0') {
                    str[n - 2] ^= 1; str[n - 1] ^= 1; str[n] ^= 1;
                    ans.push_back(n - 1);
                }
                else {
                    str[n - 3] ^= 1; str[n - 2] ^= 1; str[n - 1] ^= 1;
                    ans.push_back(n - 2); state = 1;
                  }
                }
            }
        }

        SSSS:;

        int cur = n - state; while (cur > 1 && str[cur - 1] == str[cur]) cur--;
        while (cur > 1) {
            int de = 1; while (cur > de + 1 && de <= 2 && str[cur - de] == str[cur - de - 1]) de++;
            if (de == 3) {
                str[cur - 1] ^= 1; str[cur - 2] ^= 1; str[cur - 3] ^= 1;
                ans.push_back(cur - 2); cur -= 3;
            }
            else if (de == 2) {
                if (state == 2) {
                    str[n - 1] ^= 1; str[n] ^= 1; ans.push_back(n);
                    str[cur] ^= 1; str[n - 1] ^= 1; str[n] ^= 1; ans.push_back(n - 1);
                    str[n - 1] ^= 1; str[n] ^= 1; ans.push_back(n);
                    str[cur - 2] ^= 1; str[cur - 1] ^= 1; str[cur] ^= 1; ans.push_back(cur - 1);
                    state = 0;
                }
                else {
                    str[cur] ^= 1; str[n - 1 - state] ^= 1; str[n - state] ^= 1; ans.push_back(n - 1 - state);
                    str[cur - 2] ^= 1; str[cur - 1] ^= 1; str[cur] ^= 1; ans.push_back(cur - 1);
                    state += 2; if (state == 3) {
                        str[n - 2] ^= 1; str[n - 1] ^= 1; str[n] ^= 1;
                        ans.push_back(n - 1); state = 0;
                    }
                }
            }
            else {
                if (state == 0) {
                    str[cur] ^= 1; str[cur + 1] ^= 1; ans.push_back(cur + 1);
                    str[cur - 1] ^= 1; str[cur] ^= 1; str[cur + 1] ^= 1; ans.push_back(cur);
                }
                else {
                    str[cur] ^= 1; str[cur + 1] ^= 1; str[n - state] ^= 1; ans.push_back(cur + 1);
                    str[cur - 1] ^= 1; str[cur] ^= 1; str[cur + 1] ^= 1; ans.push_back(cur);
                    state++; if (state == 3) {
                        str[n - 2] ^= 1; str[n - 1] ^= 1; str[n] ^= 1;
                        ans.push_back(n - 1); state = 0;
                    }
                }
            }

            while (cur > 1 && str[cur - 1] == str[cur]) cur--;
        }

        printf("%d\n", (int)ans.size());
        reverse(ans.begin(), ans.end());
        if (Rev) for (int &x : ans) x = n + 1 - x;
        for (int i = 0; i < (int)ans.size(); i++) printf("%d%c", ans[i], " \n"[i + 1 == (int)ans.size()]);
        if (ans.empty()) { puts(""); }
        fflush(stdout);
        assert((int)ans.size() < n);
    }
}