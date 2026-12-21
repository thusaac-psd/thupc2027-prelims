#include<bits/stdc++.h>
#define int long long
using namespace std;
// #define double long double

// const double eps = 1e-10;

struct node{ int x, y; }A[3], B[3];
node operator + (node p, node q){ return {p.x + q.x, p.y + q.y}; }
node operator - (node p, node q){ return {p.x - q.x, p.y - q.y}; }
bool operator == (node p, node q){ return p.x == q.x && p.y == q.y; }

int dis(node p, node q){ return (p.x - q.x) * (p.x - q.x) + (p.y - q.y) * (p.y - q.y); }
int n = 2;
// double a[3][3], b[3];

void solve(){
    for(int o : {0, 1, 2}) cin >> A[o].x >> A[o].y;
    for(int o : {0, 1, 2}) cin >> B[o].x >> B[o].y;
    vector<int> v1, v2;
    for(int o : {0, 1, 2}) v1.push_back(dis(A[o], A[(o + 1) % 3]));
    for(int o : {0, 1, 2}) v2.push_back(dis(B[o], B[(o + 1) % 3]));
    sort(v1.begin(), v1.end());
    sort(v2.begin(), v2.end());
    if(v1 != v2) return cout << "No\n", void();
    node X = A[0] + A[1] - A[2] - A[2], Y = A[1] + A[2] - A[0] - A[0];

    // cout << X.x << ' ' << X.y << '\n';
    // cout << Y.x << ' ' << Y.y << '\n';

    // for(int o : {0, 1, 2}){
    //     a[1][1] = X.x, a[1][2] = Y.x, b[1] = B[o].x - A[o].x;
    //     a[1][1] = X.y, a[1][2] = Y.y, b[1] = B[o].y - A[o].y;

    // }
    for(int o : {0, 1, 2}){
        int a1 = X.x, b1 = Y.x, c1 = B[o].x - A[o].x;
        int a2 = X.y, b2 = Y.y, c2 = B[o].y - A[o].y;
        int D = a1 * b2 - a2 * b1;
        if(D != 0){
            if(abs(c1 * b2 - c2 * b1) % abs(D) || abs(a1 * c2 - a2 * c1) % abs(D)){
                return cout << "No\n", void();
            }
        }else{
            if(a1 == 0 && b1 == 0 && a2 == 0 && b2 == 0){
                if(c1 != 0 || c2 != 0) return cout << "No\n", void();
            }else if(a1 == 0 && b1 == 0){
                if(c1 != 0) return cout << "No\n", void();
                if(abs(c2) % __gcd(abs(a2), abs(b2))) return cout << "No\n", void();
            }else if(a2 == 0 && b2 == 0){
                if(c2 != 0) return cout << "No\n", void();
                if(abs(c1) % __gcd(abs(a1), abs(b1))) return cout << "No\n", void();
            }else{
                if(a1 * c2 != a2 * c1) return cout << "No\n", void();
                if(b1 * c2 != b2 * c1) return cout << "No\n", void();
                if(abs(c1) % __gcd(abs(a1), abs(b1))) return cout << "No\n", void();
            }
        }
    }
    cout << "Yes\n";
}

signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);

    int T; cin >> T; while(T--) solve();
    
    return 0;
}