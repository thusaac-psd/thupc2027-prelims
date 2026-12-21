#include <bits/stdc++.h>
using namespace std;

struct Node{
    long long x,y;
    Node(){
        
    }
    Node(long long ix1,long long iy1){
        x = ix1,y = iy1;
    }
    Node operator+(const Node& o) const{
        return Node(x + o.x,y + o.y);
    }
    Node operator-(const Node& o) const{
        return Node(x - o.x,y - o.y);
    }
    Node operator*(const long long& k) const{
        return Node(k * x,k * y);
    }
};

__int128 dis(Node a,Node b){
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y);
}

bool check(Node a,Node b,Node c,Node tar){
    Node d1 = c * 2 - b - a,d2 = b * 2 - c - a;
    long long x1 = d1.x,y1 = d1.y,x2 = d2.x,y2 = d2.y;
    long long x3 = tar.x - a.x,y3 = tar.y - a.y;
    if(x1 == 0){
        return x3 % x2 == 0 && (y3 - x3 / x2 * y2) % y1 == 0;
    }
    if(x2 == 0){
        return x3 % x1 == 0 && (y3 - x3 / x1 * y1) % y2 == 0;
    }
    if(y1 == 0){
        return y3 % y2 == 0 && (x3 - y3 / y2 * x2) % x1 == 0;
    }
    if(y2 == 0){
        return y3 % y1 == 0 && (x3 - y3 / y1 * x1) % x2 == 0;
    }
    if(x1 * y2 == x2 * y1){
        return x1 * y3 == x3 * y1 && x3 % gcd(x1,x2) == 0;
    }
    long long x1_ = x1 * y1,x2_ = x2 * y1,x3_ = x3 * y1;
    long long y1_ = x1 * y1,y2_ = x1 * y2,y3_ = x1 * y3;
    if((x3_ - y3_) % (x2_ - y2_) != 0){
        return false;
    }
    long long y = (x3_ - y3_) / (x2_ - y2_);
    return (x3 - y * x2) % x1 == 0;
}

bool check2(Node a,Node b,Node c,Node ta,Node tb,Node tc){
    __int128 a1 = dis(a,b),a2 = dis(a,c);
    __int128 b1 = dis(ta,tb),b2 = dis(ta,tc);
    return (a1 == b1 && a2 == b2) || (a1 == b2 && a2 == b1);
}

bool check3(Node a,Node b,Node c,Node ta,Node tb,Node tc){
    vector<__int128> as(3,0),bs(3,0);
    as[0] = dis(a,b),as[1] = dis(a,c),as[2] = dis(b,c);
    bs[0] = dis(ta,tb),bs[1] = dis(ta,tc),bs[2] = dis(tb,tc);
    sort(as.begin(),as.end());
    sort(bs.begin(),bs.end());
    return as[0] == bs[0] && as[1] == bs[1] && as[2] == bs[2];
}

int main(){
    cin.tie(nullptr)->sync_with_stdio(false);
    int T;
    cin >> T;
    while(T --){
        Node a,b,c,ta,tb,tc;
        cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
        cin >> ta.x >> ta.y >> tb.x >> tb.y >> tc.x >> tc.y;
        if(check(a,b,c,ta) && check(b,c,a,tb) && check(c,a,b,tc) && check3(a,b,c,ta,tb,tc)){
            cout << "Yes" << "\n";
        }
        else{
            cout << "No" << "\n";
        }
        
    }
}