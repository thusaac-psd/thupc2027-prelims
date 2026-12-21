#include<bits/stdc++.h>
using namespace std;
long long T,xa,xb,xc,ya,yb,yc,ua,ub,uc,va,vb,vc,s,t;
int main(){

    cin>>T;
    while(T--){
        cin>>xa>>ya>>xb>>yb>>xc>>yc;
        cin>>ua>>va>>ub>>vb>>uc>>vc;
        long long x[3]={(abs(xa)%2),(abs(xb)%2),(abs(xc)%2)};
        long long u[3]={(abs(ua)%2),(abs(ub)%2),(abs(uc)%2)};
        sort(x,x+3);
        sort(u,u+3);
        long long y[3]={(abs(ya)%2),(abs(yb)%2),(abs(yc)%2)};
        long long v[3]={(abs(va)%2),(abs(vb)%2),(abs(vc)%2)};
        sort(y,y+3);
        sort(v,v+3);
        s = (xb-xa)*(yc-ya)-(xc-xa)*(yb-ya);
        t = (ub-ua)*(vc-va)-(uc-ua)*(vb-va);
        if(abs(s)!=abs(t)){
            cout<<"No\n";
            continue;
        }
        bool is=1;
        for(int i=0;i<3;i++){
            if(x[i]!=u[i]){
                is = 0;
            }
            if(y[i]!=v[i]){
                is = 0;
            }
        }
        if(is){
            cout<<"Yes\n";
        }
        else{
            cout<<"No\n";
        }
    }

    return 0;
}
