#include <bits/stdc++.h>
using namespace std;
struct Point{
    int x,y;
    friend bool operator<(Point a,Point b){
        return a.x!=b.x?a.x<b.x:a.y<b.y;
    }
    friend bool operator==(Point a,Point b){
        return a.x==b.x&&a.y==b.y;
    }
    friend Point operator-(Point a,Point b){
        return {a.x-b.x,a.y-b.y};
    }
    friend Point operator+(Point a,Point b){
        return {a.x+b.x,a.y+b.y};
    }
    friend long long operator*(Point a,Point b){
        return 1ll*a.x*b.y-1ll*a.y*b.x;
    }
};
bool valid(Point a,Point b,Point c){
    Point A=a+b,B=a+a-b;
    //m*A.x*A.y+n*B.x*A.y=c.x*A.y
    //m*A.y*A.x+n*B.y*A.x=c.y*A.x
    //m*A.x*B.y+n*B.x*B.y=c.x*B.y
    //m*A.y*B.x+n*B.y*B.x=c.y*B.x
    //m*(A.y*B.x-A.x*B.y)=(c.y*B.x-c.x*B.y)
    //n*(A.x*B.y-A.y*B.x)=(A.x*c.y-A.y*c.x)
    //m*A.x+n*B.x=c.x
    long long AC=A*c;
    long long AB=A*B;
    long long BA=B*A;
    long long BC=B*c;
    long long n=AC/AB;
    if(n*AB!=AC){
        return 0;
    }
    long long m=BC/BA;
    if(m*BA!=BC){
        return 0;
    }
    return 1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    int T;
    cin>>T;
    while(T--){
        Point a,b,c;
        cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
        Point A,B,C;
        cin>>A.x>>A.y>>B.x>>B.y>>C.x>>C.y;
        multiset<Point> Begin,End;
        Begin.insert(a-b);
        Begin.insert(b-c);
        Begin.insert(c-a);
        End.insert(A-B);
        End.insert(B-C);
        End.insert(C-A);
        if(Begin!=End){
            cout<<"No\n";
            continue;
        }
        if(!valid(b-a,c-a,A-a)){
            cout<<"No\n";
            continue;
        }
        if(!valid(a-b,c-b,B-b)){
            cout<<"No\n";
            continue;
        }
        if(!valid(a-c,b-c,C-c)){
            cout<<"No\n";
            continue;
        }
        cout<<"Yes\n";
    }
}