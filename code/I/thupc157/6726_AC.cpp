#include <bits/stdc++.h>
using namespace std;

struct Point {
    long long x;
    long long y;
};

int main() {
    int T;
    cin >> T;
    for (int i = 0; i < T; i++) {
        Point p1, p2, p3, q1, q2, q3;
        cin >> p1.x >> p1.y >> p2.x >> p2.y >> p3.x >> p3.y;
        cin >> q1.x >> q1.y >> q2.x >> q2.y >> q3.x >> q3.y;
        //判断全等
        long long L1 = (p1.x - p2.x) * (p1.x - p2.x) + (p1.y - p2.y) * (p1.y - p2.y) +
                       (p2.x - p3.x) * (p2.x - p3.x) + (p2.y - p3.y) * (p2.y - p3.y) +
                       (p3.x - p1.x) * (p3.x - p1.x) + (p3.y - p1.y) * (p3.y - p1.y);
        long long L2 = (q1.x - q2.x) * (q1.x - q2.x) + (q1.y - q2.y) * (q1.y - q2.y) +
                       (q2.x - q3.x) * (q2.x - q3.x) + (q2.y - q3.y) * (q2.y - q3.y) +
                       (q3.x - q1.x) * (q3.x - q1.x) + (q3.y - q1.y) * (q3.y - q1.y);
        
        if (L1 != L2) {
            cout << "No" << endl;
            continue;
        }

        //a = p2 - p1, b = p3 - p1, 把p1点平移到原点, p1,2,3在基(a, b)下坐标分别为(0,0),(1,0),(0,1)
        Point a;
        a.x = p2.x - p1.x;
        a.y = p2.y - p1.y;
        Point b;
        b.x = p3.x - p1.x;
        b.y = p3.y - p1.y;

        //平移q1, q2, q3
        q1.x -= p1.x;
        q2.x -= p1.x;
        q3.x -= p1.x;
        
        q1.y -= p1.y;
        q2.y -= p1.y;
        q3.y -= p1.y;

        //以a,b为基，q1,2,3坐标为t1,2,3;
        /*
        Point t1;
        Point t2;
        Point t3;

        t1.x = (q1.x * b.y - q1.y * b.x) / (a.x * b.y - a.y * b.x);
        t1.y = (a.x * q1.y - a.y * q1.x) / (a.x * b.y - a.y * b.x);
        t2.x = (q2.x * b.y - q2.y * b.x) / (a.x * b.y - a.y * b.x);
        t2.y = (a.x * q2.y - a.y * q2.x) / (a.x * b.y - a.y * b.x);
        t3.x = (q3.x * b.y - q3.y * b.x) / (a.x * b.y - a.y * b.x);
        t3.y = (a.x * q3.y - a.y * q3.x) / (a.x * b.y - a.y * b.x);
        */
        
        long long X1 = (q1.x * b.y - q1.y * b.x);
        long long X2 = (q2.x * b.y - q2.y * b.x);
        long long X3 = (q3.x * b.y - q3.y * b.x);
        long long Y1 = (a.x * q1.y - a.y * q1.x);
        long long Y2 = (a.x * q2.y - a.y * q2.x);
        long long Y3 = (a.x * q3.y - a.y * q3.x);
        long long K = (a.x * b.y - a.y * b.x);

        //判断坐标t1,2,3是否都为整数
        if (X1 % K != 0 || X2 % K != 0 || X3 % K != 0 ||
            Y1 % K != 0 || Y2 % K != 0 || Y3 % K != 0) {
            cout << "No" <<endl;
            continue;
        }

        //现在三角形全等，并且顶点都在整点上，只需判断xi-yi % 3是否等于i即可
        long long query1 = (q1.x * b.y - q1.y * b.x) / (a.x * b.y - a.y * b.x) - (a.x * q1.y - a.y * q1.x) / (a.x * b.y - a.y * b.x);
        long long query2 = (q2.x * b.y - q2.y * b.x) / (a.x * b.y - a.y * b.x) - (a.x * q2.y - a.y * q2.x) / (a.x * b.y - a.y * b.x);
        long long query3 = (q3.x * b.y - q3.y * b.x) / (a.x * b.y - a.y * b.x) - (a.x * q3.y - a.y * q3.x) / (a.x * b.y - a.y * b.x);
        query1 = ((query1 % 3) + 3) % 3;
        query2 = ((query2 % 3) + 3) % 3;
        query3 = ((query3 % 3) + 3) % 3;
        if (query1 % 3 != 0 || query2 % 3 != 1 || query3 % 3 != 2) {
            cout << "No" <<endl;
            continue;
        }

        else {
            cout << "Yes" << endl;
        }


    }
}