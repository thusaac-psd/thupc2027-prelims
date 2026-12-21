#include <bits/stdc++.h>
#if __linux__
#define ge getchar_unlocked
#define pu putchar_unlocked
#else
#define ge getchar
#define pu putchar
#endif
using namespace std;
typedef __int128 lll;
char ch;
template <typename T>
inline void read(T &x) {
    x=0;bool sgn=0;
    while ('0'>ch||ch>'9') ch=ge(), sgn |= (ch=='-');
    while ('0'<=ch&&ch<='9') x=x*10+ch-'0', ch=ge();
    if (sgn) x=-x;
}
template <typename T>
inline void write(T x) {
    if (x<0) pu('-'), x=-x;
    static int sta[110], top=0;
    do sta[top++]=x%10, x/=10; while (x);
    while (top) pu(sta[--top]+'0');
}
int t;
struct point{
    lll x, y;
    inline point operator-(const point &o)const{
        return {x-o.x, y-o.y};
    }
    inline lll operator*(const point &o)const{
        return x*o.y-y*o.x;
    } 
    inline void operator/=(const lll k){
        x /= k, y /= k;
    }
    inline lll dis(){return x*x+y*y;}
}A, B, C, D, E, F;
inline lll area(point &x, point &y, point &z){
    return (y-x)*(z-y)+(z-y)*(x-z)+(x-z)*(y-z);
}
inline lll dis(lll x, lll y){
    return x*x+y*y;
}
void solve(){
    read(A.x),read(A.y),read(B.x),read(B.y),read(C.x),read(C.y);
    read(D.x),read(D.y),read(E.x),read(E.y),read(F.x),read(F.y);
    lll a1 = area(A, B, C), a2 = area(D, E, F);
    // fprintf(stderr, "a1=%d a2=%d\n", int(a1), int(a2));
    a1 = a1<0?-a1:a1, a2 = a2<0?-a2:a2;
    if (a1!=a2) return cout << "No\n", void();
    point e1 = B-A, e2 = C-A;
    lll delta = e1*e2;

    lll al1 = (D-A)*e2, al2 = (E-A)*e2, al3 = (F-A)*e2;
    if (al1%delta||al2%delta||al3%delta) return cout << "No\n",void();
    al1 /= delta, al2 /= delta, al3 /= delta;
    lll bt1 = e1*(D-A), bt2 = e1*(E-A), bt3 = e1*(F-A);
    if (bt1%delta||bt2%delta||bt3%delta) return cout << "No\n",void();
    bt1 /= delta, bt2 /= delta, bt3 /= delta;
    point ta = {al1, bt1}, tb = {al2, bt2}, tc = {al3, bt3};
    vector<lll> X = {(tb-ta).dis(), (tc-tb).dis(), (tc-ta).dis()};
    vector<lll> Y = {1, 1, 2};
    sort(X.begin(), X.end());//, X.erase(unique(X.begin(), X.end()), X.end());
    // sort(Y.begin(), Y.end());//, Y.erase(unique(Y.begin(), Y.end()), Y.end());
    if (X!=Y) return cout << "No\n", void();
    // fprintf(stderr, "al1=%d al2=%d al3=%d bt1=%d bt2=%d bt3=%d\n", int(al1), int(al2), int(al3), int(bt1), int(bt2), int(bt3));
    lll val1 = (al1%3-bt1%3+6)%3, val2 = (al2%3-bt2%3+6)%3, val3 = (al3%3-bt3%3+6)%3;
    if (val1==0&&val2==1&&val3==2)cout << "Yes\n";
    else cout << "No\n";
}
int main() {
    cin >> t;
    while (t--) solve();
    return 0;
}
/*

*/