#include<bits/stdc++.h>
using namespace std;
long long T,xa,xb,xc,ya,yb,yc,ua,ub,uc,va,vb,vc;
long long s,t;
int main(){

    cin>>T;
    while(T--){
        cin>>xa>>ya>>xb>>yb>>xc>>yc;
        cin>>ua>>va>>ub>>vb>>uc>>vc;
        s = (xb-xa)*(yc-ya)-(xc-xa)*(yb-ya);
        t = (ub-ua)*(vc-va)-(uc-ua)*(vb-va);
        if(s!=t || s==0 || t==0){
            cout<<"No\n";
        }
        else if(((xa+xb+xc)&1)!=((ua+ub+uc)&1) || ((ya+yb+yc)&1)!=((va+vb+vc)&1)){
            cout<<"No\n";
        }
        else{
            cout<<"Yes\n";
        }
    }

    return 0;
}
