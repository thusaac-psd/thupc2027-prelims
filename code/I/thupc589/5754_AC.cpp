#include <cstdio>
using ll = long long;
int t, n = 3;
struct Dot{
    ll x, y;
    Dot(ll _x = 0, ll _y = 0): x(_x), y(_y) {}
    void read(){
        scanf("%lld%lld", &x, &y);
    }
    void print(){
        printf("%lld %lld\n", x, y);
    }
    Dot operator+ (const Dot &b) const{
        return Dot(x + b.x, y + b.y);
    }
    Dot operator+= (const Dot &b){
        *this += b;
        return *this;
    }
    Dot operator- (const Dot &b) const{
        return Dot(x - b.x, y - b.y);
    }
    Dot operator-= (const Dot &b){
        *this -= b;
        return *this;
    }
}p[5], q[5], targ[5], a, b;
ll cross(const Dot &a, const Dot &b){
    return a.x * b.y - a.y * b.x;
}
bool check(Dot c){
    if (cross(c, b) % cross(a, b) != 0){
        return false;
    }
    if (cross(a, c) % cross(a, b) != 0){
        return false;
    }
    ll x = cross(c, b) / cross(a, b), y = cross(a, c) / cross(a, b);
    return (x + y) % 3 == 0;
}
int main(){
    scanf("%d", &t);
    while (t--){
        for (int i = 1; i <= 3; i++){
            p[i].read();
        }
        for (int i = 1; i <= 3; i++){
            q[i].read();
            targ[i] = q[i] - p[i];
        }
        a = p[2] - p[1], b = p[3] - p[2];
        if (check(targ[1]) && check(targ[2]) && check(targ[3])){
            ll S1 = cross(p[1], p[2]) + cross(p[2], p[3]) + cross(p[3], p[1]);
            ll S2 = cross(q[1], q[2]) + cross(q[2], q[3]) + cross(q[3], q[1]);
            if (S1 < 0){
                S1 = -S1;
            }
            if (S2 < 0){
                S2 = -S2;
            }
            if (S1 == S2){
                printf("Yes\n");
            }
            else{
                printf("No\n");
            }
        }
        else{
            printf("No\n");
        }
    }
}