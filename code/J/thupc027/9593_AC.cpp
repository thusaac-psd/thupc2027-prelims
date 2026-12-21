#include <bits/stdc++.h>

using namespace std;

int flag;

inline void Step0(string &s, vector<int> &opt, int p) {
    string st = s;
    for (auto &i : st) i ^= 48;
    flag = st == "101101000101";
    if (s[p] != 0) {
        opt.emplace_back(p + 1);
        s[p] ^= 1;
        s[p + 1] ^= 1;
        int r = p + 2;
        while (r < (int)s.size() - 1 && s[r + 1] == 1) r ++ ;
        s[r] ^= 1;
    }
    int r = p;
    while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
    for (int i = p - 1; i >= 0; i -- ) {
        if (s[i] == 0) continue;
        while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
        while (r < s.size() - 3 && s[r + 1] == 1 && s[r + 2] == 1 && s[r + 3] == 1) {
            opt.emplace_back(r + 2);
            s[r + 1] ^= 1;
            s[r + 2] ^= 1;
            s[r + 3] ^= 1;
            r += 3;
            while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
        }
        // if (flag) {
        //     fprintf(stderr, "!%d %d %d\n", p, i, r);
        //     for (int i : s) fprintf(stderr, "%d", i);
        //     fprintf(stderr, "\n");
        // }
        if (i && s[i - 1] == 1) {
            opt.emplace_back(r - 1);
            s[i + 1] ^= 1;
            s[r - 1] ^= 1;
            s[r] ^= 1;
            r -= 2;
            opt.emplace_back(i);
            s[i - 1] ^= 1;
            s[i] ^= 1;
            s[i + 1] ^= 1;
        } else {
            opt.emplace_back(i + 2);
            s[i + 1] ^= 1;
            s[i + 2] ^= 1;
            if (r < (int)s.size() - 1) {
                s[r] ^= 1;
                r -= 1;
            }
            if (i) {
                opt.emplace_back(i + 1);
                s[i] ^= 1;
                s[i + 1] ^= 1;
                s[i + 2] ^= 1;
            }
        }
        // if (flag) {
        //     fprintf(stderr, "!%d %d %d\n", p, i, r);
        //     for (int i : s) fprintf(stderr, "%d", i);
        //     fprintf(stderr, "\n");
        // }
    }
}
inline void Step1(string &s, vector<int> &opt) {
    string s0 = s;
    vector<int> opt0 = opt;
    if (s.size() > 6 && s[0] == 1 && s[1] == 1 && s[2] == 1 && s[3] == 1 && s[4] == 1) {
        opt.emplace_back(3);
        s[2] ^= 1;
        s[3] ^= 1;
        s[4] ^= 1;
        opt.emplace_back(0);
        s[0] ^= 1;
        s[1] ^= 1;
    }
    if (s[0] == 1) {
        if (s[2] == 0) {
            opt.emplace_back(0);
            s[0] ^= 1;
            s[1] ^= 1;
        } else {
            opt.emplace_back(1);
            s[0] ^= 1;
            s[1] ^= 1;
            s[2] ^= 1;
        }
    }
    // if (flag) {
    //     fprintf(stderr, "*%d\n", (int)opt.size());
    //     for (int i : s) fprintf(stderr, "%d", i);
    //     fprintf(stderr, "\n");
    // }
    for (int i = 2; i < (int)s.size(); i ++ ) {
        if (s[i] == 1) {
            if (i == (int)s.size() - 1 || s[i + 1] == 0) {
                opt.emplace_back(i - 2);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                opt.emplace_back(i - 1);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                s[i] ^= 1;
            } else if(i == (int)s.size() - 2 || s[i + 2] == 0) {
                if (i == (int)s.size() - 2) {
                    opt.emplace_back(i + 1);
                    s[i] ^= 1;
                    s[i + 1] ^= 1;
                }  else if (i == 2) {
                    opt.emplace_back(0);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    opt.emplace_back(2);
                    s[0] ^= 1;
                    s[2] ^= 1;
                    s[3] ^= 1;
                    opt.emplace_back(3);
                    s[2] ^= 1;
                    s[3] ^= 1;
                    int p = 4;
                    while (p + 1 < (int)s.size() && s[p + 1] == 0) p ++ ;
                    s[p] ^= 1;
                    opt.emplace_back(2);
                    s[1] ^= 1;
                    s[2] ^= 1;
                    s[3] ^= 1;
                } else {
                    int r = i + 2;
                    while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
                    while (r < (int)s.size() - 3 && s[r + 1] == 1 && s[r + 2] == 1 && s[r + 3] == 1) {
                        opt.emplace_back(r + 2);
                        s[r + 1] ^= 1;
                        s[r + 2] ^= 1;
                        s[r + 3] ^= 1;
                        r += 3;
                        while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
                    }
                    if (r == (int)s.size() - 2 || (r < (int)s.size() - 2 && s[r + 1] == 1 && s[r + 2] == 1)) {
                        opt.emplace_back(i - 2);
                        s[i - 2] ^= 1;
                        s[i - 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[i + 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[r] ^= 1;
                        opt.emplace_back(i - 1);
                        s[i - 2] ^= 1;
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        opt.emplace_back(r + 1);
                        s[r] ^= 1;
                        s[r + 1] ^= 1;
                        if (r < (int)s.size() - 2) s[r + 2] ^= 1;
                    } else {
                        opt.emplace_back(1);
                        s[0] ^= 1;
                        s[1] ^= 1;
                        s[i - 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[i + 1] ^= 1;
                        opt.emplace_back(0);
                        s[0] ^= 1;
                        s[1] ^= 1;
                    }
                }
            } else {
                opt.emplace_back(i + 1);
                s[i] ^= 1;
                s[i + 1] ^= 1;
                s[i + 2] ^= 1;
            }
        }
    }
    if (opt.size() < s.size()) return ;
    
    s = s0;
    opt = opt0;
    if (s[0] == 1) {
        if (s[2] == 0) {
            opt.emplace_back(0);
            s[0] ^= 1;
            s[1] ^= 1;
        } else {
            opt.emplace_back(1);
            s[0] ^= 1;
            s[1] ^= 1;
            s[2] ^= 1;
        }
    }
    for (int i = 2; i < (int)s.size(); i ++ ) {
        if (s[i] == 1) {
            if (i == (int)s.size() - 1 || s[i + 1] == 0) {
                opt.emplace_back(i - 2);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                opt.emplace_back(i - 1);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                s[i] ^= 1;
            } else if(i == (int)s.size() - 2 || s[i + 2] == 0) {
                if (i == (int)s.size() - 2) {
                    opt.emplace_back(i + 1);
                    s[i] ^= 1;
                    s[i + 1] ^= 1;
                }  else if (i == 2) {
                    opt.emplace_back(0);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    opt.emplace_back(1);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    s[2] ^= 1;
                } else {
                    int r = i + 2;
                    while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
                    while (r < s.size() - 3 && s[r + 1] == 1 && s[r + 2] == 1 && s[r + 3] == 1) {
                        opt.emplace_back(r + 2);
                        s[r + 1] ^= 1;
                        s[r + 2] ^= 1;
                        s[r + 3] ^= 1;
                        r += 3;
                        while (r < (int)s.size() - 1 && s[r + 1] == 0) r ++ ;
                    }
                    if (r == (int)s.size() - 2 || (r < (int)s.size() - 2 && s[r + 1] == 1 && s[r + 2] == 1)) {
                        opt.emplace_back(i - 2);
                        s[i - 2] ^= 1;
                        s[i - 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[i + 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[r] ^= 1;
                        opt.emplace_back(i - 1);
                        s[i - 2] ^= 1;
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        opt.emplace_back(r + 1);
                        s[r] ^= 1;
                        s[r + 1] ^= 1;
                        if (r < (int)s.size() - 2) s[r + 2] ^= 1;
                    } else {
                        opt.emplace_back(1);
                        s[0] ^= 1;
                        s[1] ^= 1;
                        s[i - 1] ^= 1;
                        opt.emplace_back(i);
                        s[i - 1] ^= 1;
                        s[i] ^= 1;
                        s[i + 1] ^= 1;
                        opt.emplace_back(0);
                        s[0] ^= 1;
                        s[1] ^= 1;
                    }
                }
            } else {
                opt.emplace_back(i + 1);
                s[i] ^= 1;
                s[i + 1] ^= 1;
                s[i + 2] ^= 1;
            }
        }
    } 
    if (opt.size() < s.size()) return ;
    
    s = s0;
    opt = opt0;
    if (s[0] == 1) {
        if (s[2] == 0) {
            opt.emplace_back(0);
            s[0] ^= 1;
            s[1] ^= 1;
        } else {
            opt.emplace_back(1);
            s[0] ^= 1;
            s[1] ^= 1;
            s[2] ^= 1;
        }
    }
    for (int i = 2; i < (int)s.size(); i ++ ) {
        if (s[i] == 1) {
            if (i == (int)s.size() - 1 || s[i + 1] == 0) {
                opt.emplace_back(i - 2);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                opt.emplace_back(i - 1);
                s[i - 2] ^= 1;
                s[i - 1] ^= 1;
                s[i] ^= 1;
            } else if(i == (int)s.size() - 2 || s[i + 2] == 0) {
                if (i == (int)s.size() - 2) {
                    opt.emplace_back(i + 1);
                    s[i] ^= 1;
                    s[i + 1] ^= 1;
                }  else if (i == 2) {
                    opt.emplace_back(0);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    opt.emplace_back(2);
                    s[2] ^= 1;
                    s[3] ^= 1;
                    opt.emplace_back(3);
                    s[2] ^= 1;
                    s[3] ^= 1;
                    s[4] ^= 1;
                    opt.emplace_back(1);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    s[2] ^= 1;
                    opt.emplace_back(4);
                    s[3] ^= 1;
                    s[4] ^= 1;
                    s[5] ^= 1;
                } else {
                    opt.emplace_back(1);
                    s[0] ^= 1;
                    s[1] ^= 1;
                    s[i - 1] ^= 1;
                    opt.emplace_back(i);
                    s[i - 1] ^= 1;
                    s[i] ^= 1;
                    s[i + 1] ^= 1;
                    opt.emplace_back(0);
                    s[0] ^= 1;
                    s[1] ^= 1;
                }
            } else {
                opt.emplace_back(i + 1);
                s[i] ^= 1;
                s[i + 1] ^= 1;
                s[i + 2] ^= 1;
            }
        }
    } 
}
inline bool Solve(string s, vector<int> &opt) {
    string s0 = s;
    vector<int> opt0 = opt;
    opt.clear();
    int n = s.size();
    if (s[0] == s[1]) {
        Step1(s, opt);
        return 1;
    }
    if (s[n - 2] == s[n - 1]) {
        reverse(s.begin(), s.end());
        Step1(s, opt);
        for (int &i : opt) i = n - i - 1;
        return 1;
    }
    int CNT = 0;
    for (int i = 0; i < n - 3 && CNT < 3; i ++ )
        if (s[i] == s[i + 1] && s[i + 1] == s[i + 2]) {
            Step0(s, opt, i);
            Step1(s, opt);
            // return 1;
            if (opt.size() < n) return 1;
            CNT ++ ;
            s = s0;
            opt = opt0;
        }
    reverse(s.begin(), s.end());
     CNT = 0;
    for (int i = 0; i < n - 3 && CNT < 3; i ++ )
        if (s[i] == s[i + 1] && s[i + 1] == s[i + 2]) {
            Step0(s, opt, i);
            Step1(s, opt);
            // return 1;
            if (opt.size() < n) {
                for (int &i : opt) i = n - i - 1;
            }
            CNT ++ ;
            s = s0;
            opt = opt0;
            if (CNT == 3) return 1;
        }
    return 0;
}

inline void Check(string s, vector<int> opt) {
    string t(s.size(), 0);
    for (int &i : opt) {
        for (int j = i - 1; j >= 0; j -- )
            if (t[j] == t[i]) {
                t[j] ^= 1;
                break;
            }
        for (int j = i + 1; j < (int)s.size(); j ++ )
            if (t[j] == t[i]) {
                t[j] ^= 1;
                break;
            }
        t[i] ^= 1;
    }
    if (opt.size() > s.size() - 1 || s != t) {
        for (int i : s) printf("%d", i);
        puts("");
        for (int i : t) printf("%d", i);
        puts("");
        printf("%d\n", (int)opt.size());
        for (int &i : opt) printf("%d ", i);
        puts("");
        exit(1);
    }
}

inline void Solve(string s) {
    flag = 0;
    vector<int> opt;
    if (!Solve(s, opt)) {
        #ifndef CHECK
        puts("-1");
        #endif
        return ;
    }
    reverse(opt.begin(), opt.end());
    #ifdef CHECK
    Check(s, opt);
    #else
    printf("%d\n", (int)opt.size());
    for (int &i : opt) printf("%d ", i + 1);
    puts("");
    #endif
}

char buf[300005];

int main() {
    #ifdef CHECK
    for (int i = 3; i < 23; i ++ ) {
        for (int j = 0; j < 1 << i; j ++ ) {
            string s(i, 0);
            for (int k = 0; k < i; k ++ ) s[k] = j >> k & 1;
            Solve(s);
        }
    }
    #else
    int T;
    scanf("%d", &T);
    while (T -- ) {
        int n;
        scanf("%d%s", &n, buf);
        for (int i = 0; i < n; i ++ ) buf[i] ^= '0';
        Solve(string(buf, buf + n));
    }
    #endif
}