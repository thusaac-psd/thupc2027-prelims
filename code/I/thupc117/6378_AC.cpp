#include<bits/stdc++.h>
using namespace std;

#define int long long
#define pir array<int, 2>
int T;
pir s[3], t[3];

bool ok;
inline pir fj(pir e1, pir e2, pir a){
    ok = true;
    int kx = a[0] * e2[1] - e2[0] * a[1], yy = e1[0] * e2[1] - e2[0] * e1[1];
    int px = e1[0] * a[1] - e1[1] * a[0];
    if(kx % yy != 0 || px % yy != 0) return ok = false, (pir) {0, 0};
    return (pir) {kx / yy, px / yy};
}

inline pir operator - (const pir &A, const pir &B){
    return (pir) {A[0] - B[0], A[1] - B[1]};
}

pir a[3], b[3];
int p[3], q[3];
inline bool chk(){
    p[0] = 0, p[1] = 1, p[2] = 2;
    pir e1 = a[1] - a[0], e2 = a[2] - a[0];
    do{
        b[0] = t[p[0]], b[1] = t[p[1]], b[2] = t[p[2]];
        if(b[1] - b[0] != e1 || b[2] - b[0] != e2) continue;
        pir mb = b[0] - a[0];
        pir ovo = fj(e1, e2, mb);
        if(!ok) continue;
        for(int i = 0; i < 3; ++i) q[i] = ((i + ovo[0] - ovo[1]) % 3 + 3) % 3;
        if(p[0] == q[0] && p[1] == q[1] && p[2] == q[2]) return true;
    }while(next_permutation(p, p + 3));
    return false;
}
signed main(){
    cin >> T;
    while(T--){
        for(int i = 0; i < 3; ++i) cin >> s[i][0] >> s[i][1];
        for(int i = 0; i < 3; ++i) cin >> t[i][0] >> t[i][1];
        a[0] = s[0], a[1] = s[1], a[2] = s[2];
        if(chk()) cout << "Yes\n";
        else{
            a[0] = s[0], a[1] = s[1], a[2] = {s[0][0] + s[1][0] - s[2][0], s[0][1] + s[1][1] - s[2][1]};
            if(chk()) cout << "Yes\n";
            else cout << "No\n";
        } 
    }
    return 0;
}