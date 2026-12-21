#include<bits/stdc++.h>
using namespace std;

#define vec basic_string
const int N = 3e5 + 5;
int T, n;
bool a[N];
string str;
vec<int> Ans; 

int l, r;
inline void myz_move(bool dir){
    if(!dir){ //l to r
        int ct = 0;
        for(int i = l - 1; i; --i){
            if(a[i] != 1) break;
            ++ct;
        }
        if(ct == 1){
            a[l - 1] = 0, a[r] = 1; 
            Ans += l + 1, Ans += l;
        }
        else{
            a[l - 2] = a[l - 1] = 0, a[r - 1] = a[r] = 1;
            Ans += r - 1, Ans += l - 1;
        }
        l -= ct, r -= ct;
    }
    else{ //r to l
        int ct = 0;
        for(int i = r + 1; i <= n; ++i){
            if(a[i] != 1) break;
            ++ct;
        }
        if(ct == 1){
            a[r + 1] = 0, a[l] = 1;
            Ans += r - 1, Ans += r;
        }
        else{
            a[r + 1] = a[r + 2] = 0, a[l] = a[l + 1] = 1;
            Ans += l + 1, Ans += r + 1;
        }
        l += ct, r += ct;
    }
}
inline void debug(){
    cout << l << ' ' << r << ' ' << Ans.size() << '\n';
}
inline void kill_r(int ppp){
    int r = n - ppp;
    if(ppp % 3 == 0){
        for(int i = n - 1; i >= r + 1; i -= 3) Ans += i;
    } 
    else if(ppp % 3 == 1){
        if(ppp == 1) Ans += n - 2, Ans += n - 1;
        else{
            for(int i = r + 1; i < n - 3; i += 3) Ans += i;
            Ans += n - 2, Ans += n;
        }
    }
    else{
        for(int i = r + 1; i < n - 1; i += 3) Ans += i;
        Ans += n;
    }
}
inline void kill_l(int ppp){
    int l = ppp + 1;
    if(ppp % 3 == 0){
        for(int i = 2; i <= ppp; i += 3) Ans += i;
    } 
    else if(ppp % 3 == 1){
        if(ppp == 1) Ans += 3, Ans += 2;
        else{
            for(int i = ppp - 1; i > 4; i -= 3) Ans += i;
            Ans += 3, Ans += 1;
        }
    }
    else{
        for(int i = ppp - 1; i > 2; i -= 3) Ans += i;
        Ans += 1;
    }
}
signed main(){
    ios::sync_with_stdio(false), cin.tie(0), cout.tie(0); 
    cin >> T;
    while(T--){
        cin >> n >> str; Ans.clear(); a[0] = a[n + 1] = true;
        bool al0 = true;
        for(int i = 1; i <= n; ++i) a[i] = str[i - 1] - '0', al0 &= (!a[i]);
        if(al0) {cout << "0\n\n"; continue;}
        if(n == 1) {cout << "-1\n"; continue;}

        bool exi = false;
        exi |= (a[1] == a[2]), exi |= (a[n - 1] == a[n]);
        for(int i = 1; i <= n - 2; ++i) exi |= (a[i] == a[i + 1] && a[i] == a[i + 2]);
        if(!exi) {cout << "-1\n"; continue;} 

        if(n == 2){
            if(!a[1]) cout << "0\n\n";
            else cout << "1\n1\n";
            continue;
        }

        for(int i = 1; i <= n - 2; ++i){
            if(a[i] && a[i + 1] && a[i + 2]){
                a[i] = a[i + 1] = a[i + 2] = 0;
                Ans += i + 1;
            }
        }

        if(a[1] == a[2] && a[1]) a[1] = a[2] = 0, Ans += 1;
        if(a[n - 1] == a[n] && a[n]) a[n - 1] = a[n] = 0, Ans += n;

        l = r = -1;
        for(int i = 1; i <= n - 2; ++i){
            if(!a[i] && (i == 1 || a[i - 1])){
                int j = i; while(!a[j]) ++j;
                if(j - i >= 3){
                    l = i, r = j - 1; break;
                }
            }
        }
        // debug();

        if(l == -1){
            if(a[1] == a[2]){
                a[1] = a[2] = 1, Ans += 1;
                int j = 2; while(j < n && a[j + 1]) ++j;
                kill_l(j); for(int i = 1; i <= j; ++i) a[j] = 0;
                l = 1, r = j;
            }
            else{
                a[n - 1] = a[n] = 1, Ans += n;
                int j = n - 1; while(j > 1 && a[j - 1]) --j;
                kill_r(n - j + 1); for(int i = n - j + 1; i <= n; ++i) a[j] = 0;
                l = n - j + 1, r = n; 
            }
        }
        
        int ct = 0;
        for(int i = 1; i <= n; ++i) ct += a[i];
        if(ct == 1){
            if(l > 1) Ans += l + 1, Ans += l;
            else Ans += r - 1, Ans += r;
        }
        else{
            while(l > 1){
                while(l > 1 && !a[l - 1]) --l;
                myz_move(false);
            }
            if(r < n){
                bool qwq = true;
                for(int i = r + 1; i <= n; ++i) qwq &= a[i];
                if(qwq) kill_r(n - r);
                else{
                    int j = r + 1; while(j < n && a[j + 1]) ++j;
                    while(j - r >= 3){
                        a[r + 1] = a[r + 2] = a[r + 3] = 0, Ans += r + 2;
                        r = r + 3;
                    } 
                    while(r < n){
                        while(r < n && !a[r + 1]) ++r;
                        myz_move(true);
                    }
                }
            }
            // cout << l << ' ' << r << ' ' << Ans.size() << endl;
            int ppp = 0;
            while(ppp < n && a[ppp + 1]) ++ppp;
            kill_l(ppp);
        }

        cout << Ans.size() << '\n';
        // assert(Ans.size() < n);
        reverse(Ans.begin(), Ans.end());
        for(auto i : Ans) cout << i << ' ';
        cout << '\n';
    }
    return 0;
}
/*
2
13
1101100011011
13
1101100011011
10
5 2 14 6 9 4 4 2 13 1
*/