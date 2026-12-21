#include<bits/stdc++.h>
#define int long long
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
void solve(){
    cin>>A.x>>A.y>>B.x>>B.y>>C.x>>C.y;
    cin>>D.x>>D.y>>E.x>>E.y>>F.x>>F.y;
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
        int A1=(B-A).x,A2=(C-A).x,A3=(D-A).x;
        int B1=(B-A).y,B2=(C-A).y,B3=(D-A).y;
        int yk=A2*B1-A1*B2,ys=A3*B1-A1*B3;
        if (ys%yk){
            cout<<"No\n";
        }
        else {
            int y=ys/yk;
            if (!A1){
                if ((B3-B2*y)%B1){
                    cout<<"No\n";
                }
                else {
                    int x=(B3-B2*y)/B1;
                    y=(y%3+3)%3,x=(x%3+3)%3;
                    if (x==y){
                        cout<<"Yes\n";
                    }
                    else cout<<"No\n";
                }
            }
            else{
                if ((A3-A2*y)%A1){
                    cout<<"No\n";
                }
                else {
                    int x=(A3-A2*y)/A1;
                    y=(y%3+3)%3,x=(x%3+3)%3;
                    if (x==y){
                        cout<<"Yes\n";
                    }
                    else cout<<"No\n";
                }
            }
        }
    }
    else cout<<"No\n";
}
signed main(){
    int t=1;
    cin>>t;
    while (t--)solve();
    return 0;
}