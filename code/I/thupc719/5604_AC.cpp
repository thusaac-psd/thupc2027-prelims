#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair <int,int> pii;

struct point{
    int x,y;
    point (int _x = 0,int _y = 0) : x(_x), y(_y) {}
};
point operator - (const point &p1,const point &p2){
    return point(p1.x - p2.x,p1.y - p2.y);
}

// (xj + xk − xi, yj + yk − yi)
point refl(point j,point k,point i){
    return point(j.x + k.x - i.x,j.y + k.y - i.y);
}

ll det (point p1,point p2){
    return 1ll * p1.x * p2.y - 1ll * p2.x * p1.y;
}

bool chk(ll x,ll y){
    if(y == 0) return x == 0;
    return x % y == 0;
}

bool solve(){
    int n = 3;
    point p[3],q[3];
    for(int i = 0;i < n;i ++) cin >> p[i].x >> p[i].y;
    for(int i = 0;i < n;i ++) cin >> q[i].x >> q[i].y;
    point d = refl(p[0],p[1],p[2]);
    point v1 = refl(p[1],p[2],p[0]) - p[0],v2 = refl(p[1],d,p[0]) - p[0],v3 = q[0] - p[0];
    // cout << v1.x << ',' << v1.y << ' ' << v2.x << ',' << v2.y << ' ' << v3.x << ',' << v3.y << endl;
    if(!chk(det(v1,v3),det(v1,v2)) || !chk(det(v2,v3),det(v1,v2))) return 0;
    vector <pii> retp,retq;
    for(int i = 0;i < n;i ++){
        retp.push_back({p[i].x - p[(i + 1) % n].x,p[i].y - p[(i + 1) % n].y});
        retq.push_back({q[i].x - q[(i + 1) % n].x,q[i].y - q[(i + 1) % n].y});
    }
    sort(retp.begin(),retp.end());
    sort(retq.begin(),retq.end());
    // for(auto [x,y] : retp) cout << x << ',' << y << ' '; cout << endl;
    // for(auto [x,y] : retq) cout << x << ',' << y << ' '; cout << endl;
    return retp == retq;
}

int main(){
    ios::sync_with_stdio(false);
    int T;
    cin >> T;
    while(T --){
        cout << (solve() ? "Yes" : "No") << '\n';
    }
    return 0;
}