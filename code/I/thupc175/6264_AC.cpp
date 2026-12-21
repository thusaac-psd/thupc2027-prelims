#include "bits/stdc++.h"
#define f(i ,m ,n ,x) for (int i = (m) ,i##end = (n) ; i <= i##end ; i += (x))

using i128 = __int128 ;

struct Point {
    i128 x ,y ; 
    Point operator + (const Point &o) const { return (Point){x + o.x ,y + o.y} ;}
    Point operator - (const Point &o) const { return (Point){x - o.x ,y - o.y} ;}
    Point operator - () const { return (Point){-x ,-y} ;}
    bool operator == (const Point &o) const { return x == o.x && y == o.y ;}
} ;

struct Diff { Point x ,y ;} ;

i128 cross (Point a ,Point b) { return a.x * b.y - a.y * b.x ;}
i128 abs (i128 x) { return x >= 0 ? x : -x ;}

i128 gcd (i128 a ,i128 b) {
    a = abs (a) ,b = abs (b) ;
    if (a < b) std :: swap (a ,b) ;
    while (b) {
        i128 t = a % b ;
        a = b ,b = t ;
    } return a ;
}

bool Check (Point t ,Point p1 ,Point p2 ,Point p3) {
    Point d1 = p2 + p3 - p1 - p1 ;
    Point d2 = p1 + p3 - p2 - p2 ;
    Point d3 = p1 + p2 - p3 - p3 ;

    Point ds[3] = {d1 ,d2 ,d3} ;
    i128 Delta = cross (d1 ,d2) ;

    if (Delta) {
        i128 m_num = cross (t ,d2) ,n_num = cross (d1 ,t) ;
        return (m_num % Delta == 0) && (n_num % Delta == 0) ;
    }

    Point gv = (Point){0 ,0} ; bool has(false) ;
    f (i ,0 ,2 ,1) if (ds[i].x || ds[i].y) {
        gv = ds[i] ;
        has = true ; break ;
    }

    if (!has) return !t.x && !t.y ;
    if (cross (t ,gv) != 0) return false ;

    bool useX(false) ;
    f (i ,0 ,2 ,1) if (ds[i].x) { useX = true ; break ;}

    i128 g = 0 ;
    if (useX) {
        f (i ,0 ,2 ,1) g = gcd (g ,ds[i].x) ;
        return t.x % g == 0 ;
    } else {
        f (i ,0 ,2 ,1) g = gcd (g ,ds[i].y) ;
        return t.y % g == 0 ;
    }
}

signed main (void) {
    std :: ios_base :: sync_with_stdio (false) ,
    std :: cin.tie (nullptr) ,std :: cout.tie (nullptr) ;

    auto readpt = [](void) {
        long long x ,y ;
        std :: cin >> x >> y ;
        return (Point){(i128)x ,(i128)y} ;
    } ;

    int T ; std :: cin >> T ; while (T --> 0) {
        Point p1 = readpt () ;
        Point p2 = readpt () ;
        Point p3 = readpt () ;
        Point q1 = readpt () ;
        Point q2 = readpt () ;
        Point q3 = readpt () ;

        Point d1 = p1 - p3 ,d2 = p2 - p3 ,e1 = q1 - q3 ,e2 = q2 - q3 ;
        Diff cand[6] ;
        cand[0] = (Diff){d1 ,d2} ;
        cand[1] = (Diff){d2 - d1 ,d2} ;
        cand[2] = (Diff){d1 ,d1 - d2} ;
        cand[3] = (Diff){-d2 ,-d1} ;
        cand[4] = (Diff){-d2 ,d1 - d2} ;
        cand[5] = (Diff){d2 - d1 ,-d1} ;

        Point t = q3 - p3 ;
        bool flag(false) ;
        f (i ,0 ,5 ,1) if (e1 == cand[i].x && e2 == cand[i].y) {
            if (Check (t ,p1 ,p2 ,p3)) { flag = true ; break ;}
        }

        if (flag) std :: cout << "Yes\n" ; else std :: cout << "No\n" ;
    }
}