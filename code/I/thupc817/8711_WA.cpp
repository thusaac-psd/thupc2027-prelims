#include <bits/stdc++.h>

struct Point {
    long long x, y;
} a[3], b[3];
bool check() {
    long long x = b[0].x - a[0].x, y = b[0].y - a[0].y;
    for (int i = 1; i <= 2; ++i)
        if (x != b[i].x - a[i].x || y != b[i].y - a[i].y)
            return false;
    // for(auto i:{0,1,2}) std::cout<<a[i].x<<' '<<a[i].y<<'\n';
    long long x1=(a[1].x-a[0].x)*3,x2=(a[2].x-a[0].x)*3;
    long long y1=(a[1].y-a[0].y)*3,y2=(a[2].y-a[0].y)*3;
    if(x2*y1-x1*y2==0){
        return (x*y2-y*x2)==0 && (x*y1-y*x1)==0;
    }
    return (x*y2-y*x2)%(x2*y1-x1*y2)==0 && (x*y1-y*x1)%(x2*y1-x1*y2)==0;
}

void solve() {
    for (int i = 0; i < 3; ++i)
        std::cin >> a[i].x >> a[i].y;
    for (int i = 0; i < 3; ++i)
        std::cin >> b[i].x >> b[i].y;
    if (check())
        return std::cout << "Yes\n", void();
    for(int i=6;i>0;i--){
        Point t[3]={a[0],a[1],a[2]};
        for(int j=0;j<6;j++){
            a[j%3].x = a[(j+1)%3].x + a[(j+2)%3].x - a[j%3].x;
            a[j%3].y = a[(j+1)%3].y + a[(j+2)%3].y - a[j%3].y;
            if (check())
                return std::cout << "Yes\n", void();
        }
        for(auto i:{0,1,2}) a[i]=t[i];
        a[i%3].x = a[(i+1)%3].x + a[(i+2)%3].x - a[i%3].x;
        a[i%3].y = a[(i+1)%3].y + a[(i+2)%3].y - a[i%3].y;
    }
    std::cout << "No\n";
}

int main() {
    std::cin.tie(0), std::cout.tie(0), std::ios::sync_with_stdio(false);
    int t;
    std::cin >> t;
    while (t--)
        solve();
    return 0;
}