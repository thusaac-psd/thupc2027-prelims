#include <iostream>
#include <cstring>
#include <cstdio>

using namespace std;

struct Point {
    long long x, y;

    Point(long long a = 0, long long b = 0) {
        x = a;
        y = b;
    }

    friend Point operator - (Point A, Point B) {
        return Point(A.x - B.x, A.y - B.y);
    }

    friend bool operator == (Point A, Point B) {
        return A.x == B.x && A.y == B.y;
    }

    Point& scale(long long v) {
        x *= v;
        y *= v;
        return *this;
    }
};

// A·x+B·y=C, calc (x,y)
pair<bool, Point> solve(Point A, Point B, Point C) {
    // printf("(%lld,%lld) (%lld,%lld) (%lld,%lld)\n", A.x, A.y, B.x, B.y, C.x, C.y);
    long long m = A.x * B.y - A.y * B.x;
    if(m == 0) return make_pair(false, Point(0, 0));
    long long x = C.y * B.x - C.x * B.y;
    long long y = C.x * A.y - C.y * A.x;
    // printf("%lld,%lld %lld?", x, y, m);
    bool flag = (x % m == 0) && (y % m == 0);
    if(flag) printf("1\n");
    return make_pair(flag, Point(x / m, y / m));
}

int t;

int main() {
    scanf("%d", &t);
    while(t--) {
        Point P[3];
        Point Q[3];
        for(int i = 0, x, y;i < 3;i++) {
            scanf("%d%d", &x, &y);
            P[i] = Point(x, y);
        }
        for(int i = 0, x, y;i < 3;i++) {
            scanf("%d%d", &x, &y);
            Q[i] = Point(x, y);
        }
        Point V[2] = {(P[1] - P[0]).scale(3), (P[2] - P[0]).scale(3)};
        bool flag = false;
        for(int i = 0;i < 3;i++) {
            for(int k = 0;k < 3;k++) {
                if(Q[1] - Q[0] == P[1] - P[0] && Q[2] - Q[0] == P[2] - P[0]) {
                    flag |= solve(V[0], V[1], Q[0] - P[0]).first;
                }
                int j = (k + 3 - i) % 3;
                P[j] = Point(P[(j + 1) % 3].x + P[(j + 2) % 3].x - P[j].x, P[(j + 1) % 3].y + P[(j + 2) % 3].y - P[j].y);
                P[(j + 2) % 3] = Point(P[(j + 1) % 3].x + P[j].x - P[(j + 2) % 3].x, P[(j + 1) % 3].y + P[j].y - P[(j + 2) % 3].y);
            }
            int j = (3 - i) % 3;
            P[(j + 2) % 3] = Point(P[(j + 1) % 3].x + P[j].x - P[(j + 2) % 3].x, P[(j + 1) % 3].y + P[j].y - P[(j + 2) % 3].y);
            P[j] = Point(P[(j + 1) % 3].x + P[(j + 2) % 3].x - P[j].x, P[(j + 1) % 3].y + P[(j + 2) % 3].y - P[j].y);
        }
        P[2] = Point(P[0].x + P[1].x - P[2].x, P[0].y + P[1].y - P[2].y);
        for(int i = 0;i < 3;i++) {
            for(int k = 0;k < 3;k++) {
                if(Q[1] - Q[0] == P[1] - P[0] && Q[2] - Q[0] == P[2] - P[0]) {
                    flag |= solve(V[0], V[1], Q[0] - P[0]).first;
                }
                int j = (k + 3 - i) % 3;
                P[j] = Point(P[(j + 1) % 3].x + P[(j + 2) % 3].x - P[j].x, P[(j + 1) % 3].y + P[(j + 2) % 3].y - P[j].y);
                P[(j + 2) % 3] = Point(P[(j + 1) % 3].x + P[j].x - P[(j + 2) % 3].x, P[(j + 1) % 3].y + P[j].y - P[(j + 2) % 3].y);
            }
            int j = (3 - i) % 3;
            P[(j + 2) % 3] = Point(P[(j + 1) % 3].x + P[j].x - P[(j + 2) % 3].x, P[(j + 1) % 3].y + P[j].y - P[(j + 2) % 3].y);
            P[j] = Point(P[(j + 1) % 3].x + P[(j + 2) % 3].x - P[j].x, P[(j + 1) % 3].y + P[(j + 2) % 3].y - P[j].y);
        }
        printf(flag ? "Yes\n" : "No\n");
    }
    return 0;
}
