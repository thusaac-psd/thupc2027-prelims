#include <bits/stdc++.h>
#define int long long
#define fo(i, l, r) for(int i = (l); i <= (r); ++i)
#define y1 zhang_kevin
using namespace std;
int t,x1,x2,x3,y1,y2,y3,u1,u2,u3,v1,v2,v3;
map<int,int> mp;
int dis(int p1,int q1,int p2,int q2){
    return (p2-p1)*(p2-p1)+(q2-q1)*(q2-q1);
}
bool qd(){
    mp.clear();
    mp[dis(x1,y1,x2,y2)]++,mp[dis(x1,y1,x3,y3)]++,mp[dis(x3,y3,x2,y2)]++;
    mp[dis(u1,v1,u2,v2)]--,mp[dis(u1,v1,u3,v3)]--,mp[dis(u3,v3,u2,v2)]--;
    if(mp[dis(u1,v1,u2,v2)]!=0)return 0;
    if(mp[dis(u1,v1,u3,v3)]!=0)return 0;
    if(mp[dis(u3,v3,u2,v2)]!=0)return 0;
    return 1;
}
complex<int> x[4], y[4];
inline int cross(complex<int> x, complex<int> y){
    return x.real() * y.imag() - x.imag() * y.real();
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(0), cout.tie(0);
    cin>>t;
    while(t--){
        cin>>x1>>y1>>x2>>y2>>x3>>y3;
        cin>>u1>>v1>>u2>>v2>>u3>>v3;
        // if(!qd()){
        //     cout<<"NO\n";
        //     continue;
        // }
        x[1] = (complex<int>){x1, y1} - (complex<int>){x2, y2};
        x[2] = (complex<int>){x2, y2} - (complex<int>){x3, y3};
        x[3] = (complex<int>){x3, y3} - (complex<int>){x1, y1};
        y[1] = (complex<int>){u1, v1} - (complex<int>){u2, v2};
        y[2] = (complex<int>){u2, v2} - (complex<int>){u3, v3};
        y[3] = (complex<int>){u3, v3} - (complex<int>){u1, v1};
        if(!is_permutation(x + 1, x + 4, y + 1)){
            cout << "No" << '\n';
            continue;
        }
        auto p = (complex<int>){u1, v1} - (complex<int>){x1, y1};
        int xx = cross(-x[3], p), yy = cross(p, x[1]), d = cross(x[1], -x[3]);
        if(xx % d != 0 || yy % d != 0){
            cout << "No" << '\n';
            continue;
        }
        xx /= d, yy /= d;
        cout << (((xx - yy) % 3 == 0) ? "Yes" : "No") << '\n';
    }
    return 0;
}