#include<bits/stdc++.h>
using namespace std;
typedef long long LL;
const int MAXN=1e5+5;
struct Point {
    int x,y;
    friend Point operator-(Point a,Point b) {return Point{a.x-b.x,a.y-b.y};}
    friend LL operator*(Point a,Point b) {return 1ll*a.x*b.y-1ll*a.y*b.x;}
    friend bool operator==(Point a,Point b) {return a.x==b.x&&a.y==b.y;}
    friend bool operator<(Point a,Point b) {
        return (a.x==b.x?a.y<b.y:a.x<b.x);
    }
}A[3],B[3],C[3],D[3];
bool check() {
    C[0]=A[1]-A[2],C[1]=A[2]-A[0],C[2]=A[0]-A[1];
    D[0]=B[1]-B[2],D[1]=B[2]-B[0],D[2]=B[0]-B[1];
    sort(C,C+3),sort(D,D+3);
    for(int i=0;i<3;++i) {
        if(!(C[i]==D[i])) return 0;
    }
    Point X=A[1]-A[0],Y=A[2]-A[0],Z=B[0]-A[0];
    LL a=Z*Y,b=X*Z,c=X*Y;
    // cerr<<a<<' '<<b<<' '<<c<<endl;
    if(a%c!=0||b%c!=0) return 0;
    LL xx=a/c,yy=b/c;
    // cerr<<a<<' '<<b<<' '<<c<<' '<<xx<<' '<<yy<<endl;
    return (xx%3+3)%3==(yy%3+3)%3;
}
int T;
signed main() {
    ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
    cin>>T;
    while(T--) {
        for(int i=0;i<3;++i) cin>>A[i].x>>A[i].y;
        for(int i=0;i<3;++i) cin>>B[i].x>>B[i].y;
        if(check()) cout<<"Yes"<<endl;
        else cout<<"No"<<endl;
    }
    return 0;
}
/*
g++ 2.cpp -O2 -std=c++14 -o 2&&2 < in.txt > out.txt
*/
