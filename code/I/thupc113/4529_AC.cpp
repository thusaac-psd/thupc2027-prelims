#include<bits/stdc++.h>
#define int __int128
using namespace std;
struct Vector{
    int x,y;
    bool operator ==(const Vector b)const{
        return x==b.x&&y==b.y;
    }
}A,B,C,D,E,F;
Vector operator - (Vector x,Vector y){
    return {x.x-y.x,x.y-y.y};
}
bool check(Vector A,Vector B,Vector C,Vector D){
    int A1=(B-A).x,A2=(C-A).x,A3=(D-A).x;
    int B1=(B-A).y,B2=(C-A).y,B3=(D-A).y;
    int yk=A2*B1-A1*B2,ys=A3*B1-A1*B3;
    if (ys%yk){
        return 0;
    }
    else {
        int y=ys/yk;
        if (!A1){
            if ((B3-B2*y)%B1){
                return 0;
            }
            else {
                int x=(B3-B2*y)/B1;
                y=(y%3+3)%3,x=(x%3+3)%3;
                if (x==y){
                    return 1;
                }
                else return 0;
            }
        }
        else{
            if ((A3-A2*y)%A1){
                return 0;
            }
            else {
                int x=(A3-A2*y)/A1;
                y=(y%3+3)%3,x=(x%3+3)%3;
                if (x==y){
                    return 1;
                }
                else return 0;
            }
        }
    }
}
void solve(){
    long long x,y;
    cin>>x>>y;
    A={x,y};
    cin>>x>>y;
    B={x,y};
    cin>>x>>y;
    C={x,y};
    cin>>x>>y;
    D={x,y};
    cin>>x>>y;
    E={x,y};
    cin>>x>>y;
    F={x,y};
    int flag=0;
    if (F-D==C-A&&F-E==C-B&&E-D==B-A){
        flag=1;
    }
    else if (D-F==B-A&&E-D==C-B&&E-F==C-A){
        flag=1;
    }
    else if (F-E==B-A&&D-F==C-B&&D-E==C-A){
        flag=1;
    }
    else if (D-F==B-A&&D-E==C-A&&E-F==B-C){
        flag=1;
    }
    else if (E-D==B-A&&F-D==B-C&&E-F==C-A){
        flag=1;
    }
    else if (F-E==B-A&&F-D==C-A&&D-E==B-C){
        flag=1;
    }
    else flag=0;
    if (flag){
        if (check(A,B,C,D)&&check(B,C,A,E)&&check(C,A,B,F)){
            cout<<"Yes\n";
        }
        else cout<<"No\n";
    }
    else cout<<"No\n";
}
signed main(){
    long long t=1;
    cin>>t;
    while (t--)solve();
    return 0;
}