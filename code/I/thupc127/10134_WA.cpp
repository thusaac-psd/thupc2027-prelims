#include<bits/stdc++.h>
#define debug() cout<<"_Liyx_ is tangwang"<<endl
#define endl '\n'
using namespace std;

typedef long long ll;
struct P{
    int x, y;
    P operator - (const P &t)const{
        return {x - t.x, y - t.y};
    }
    P operator -()const{
        return {-x, -y};
    }
    bool operator == (const P &t)const{
        return (x == t.x && y == t.y);
    }
};
P p[4], q[4];

void solve(){
    for(int i = 1; i <= 3; i ++) cin >> p[i].x >> p[i].y;
    for(int i = 1; i <= 3; i ++) cin >> q[i].x >> q[i].y;

    bool flag = false;
    P a = p[2] - p[1], b = p[3] - p[1], A = q[2] - q[1], B = q[3] - q[1];
    P chk[6][2] = {{a, b}, {-b, -a}, {b - a, b}, {a, a - b}, {-b, a - b}, {b - a, -a}};
    for(int i = 0; i < 6; i ++){
        if(A == chk[i][0] && B == chk[i][1]) flag = true;
    }
    P c = q[1] - p[1];
    ll det = a.x * b.y - a.y * b.x;
    ll u = c.x * b.y - c.y * b.x, v = a.x * c.y - a.y * c.x;
    if(flag && u % det == 0 && v % det == 0){
        ll nu = u / det, nv = v / det;
        if (((nu - nv) % 3 + 3) % 3 == 0) flag = true;
        else flag = false;
    }else flag = false;

    if(flag) cout << "Yes" << endl;
    else cout << "No" << endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    
    int T;
    cin >> T;
    while(T --) solve();

    return 0;
}