#include <iostream>
using namespace std;

typedef long long ll;

int times;
ll x1_, x2_, x3_, y1_, y2_, y3_;
ll u1, u2, u3, v1, v2, v3;

struct vec
{
    ll x, y;
    vec(ll x_ = 0, ll y_ = 0) { this->x = x_, this->y = y_; };
    vec operator+(const vec& obj) const { return vec(this->x + obj.x, this->y + obj.y); }
    vec operator-(const vec& obj) const { return vec(this->x - obj.x, this->y - obj.y); }
    ll operator^(const vec& obj) const { return  this->x * obj.y - this->y * obj.x; }
};

int main() {
    ios::sync_with_stdio(false);
    cin >> times;
    while(times--) {
        cin >> x1_ >> y1_ >> x2_ >> y2_ >> x3_ >> y3_;
        cin >> u1 >> v1 >> u2 >> v2 >> u3 >> v3;
        vec p1(x1_, y1_), p2(x2_, y2_), p3(x3_, y3_);
        vec q1(u1, v1), q2(u2, v2), q3(u3, v3);
        vec i_p = p2 - p1, j_p = p3 - p1, sum_p = p1 + p2 + p3;
        vec i_q = q2 - q1, j_q = q3 - q1, sum_q = q1 + q2 + q3;
        ll areaP = i_p ^ j_p, areaQ = i_q ^ j_q;

        if (areaP != areaQ) { cout << "No\n"; continue; }
        if ((i_q ^ j_p) % areaP != 0 || (i_p ^ i_q) % areaP != 0 || (j_q ^ j_p) % areaP != 0 || (i_p ^ j_q) % areaP != 0) {
            cout << "No\n"; continue;
        }

        vec d;
        if ((areaP > 0 && areaQ > 0) || (areaP < 0 && areaQ < 0)) { d = sum_q - sum_p; }
        else { d = sum_q + sum_p; }
        areaP = areaP < 0 ? -areaP : areaP;
        if ((d ^ j_p) % (3 * areaP) == 0 && (i_p ^ d) % (3 * areaP) == 0) { cout << "Yes\n"; }
        else { cout << "No\n"; }
    }
    return 0;
}
