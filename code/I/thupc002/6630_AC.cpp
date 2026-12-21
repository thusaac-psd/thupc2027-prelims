#include<bits/stdc++.h>
#define ll long long
#define int __int128
#define pii pair<int,int>
#define x first
#define y second
using namespace std;
ll T;
pii pX,pY,pZ;
pii qX,qY,qZ;
pii operator-(pii A,pii B){
    return {A.x-B.x,A.y-B.y};
}
pii operator+(pii A,pii B){
    return {A.x+B.x,A.y+B.y};
}
pii operator-(pii A){
    return {-A.x,-A.y};
}
void Solve(){
    //cin>>pX.x>>pX.y>>pY.x>>pY.y>>pZ.x>>pZ.y;
    //cin>>qX.x>>qX.y>>qY.x>>qY.y>>qZ.x>>qZ.y;
    ll pxx,pxy,pyx,pyy,pzx,pzy,qxx,qxy,qyx,qyy,qzx,qzy;
    cin>>pxx>>pxy>>pyx>>pyy>>pzx>>pzy;
    cin>>qxx>>qxy>>qyx>>qyy>>qzx>>qzy;
    pX.x=pxx,pX.y=pxy,pY.x=pyx,pY.y=pyy,pZ.x=pzx,pZ.y=pzy;
    qX.x=qxx,qX.y=qxy,qY.x=qyx,qY.y=qyy,qZ.x=qzx,qZ.y=qzy;
    pii awa={pY.x+pZ.x-2*pX.x,pY.y+pZ.y-2*pX.y},qwq={3*pY.x-3*pX.x,3*pY.y-3*pX.y};
    int X=qX.x-pX.x,Y=qX.y-pX.y;
    int A,B;
    if((X*awa.y-Y*awa.x)%(qwq.x*awa.y-qwq.y*awa.x)==0){
        B=(X*awa.y-Y*awa.x)/(qwq.x*awa.y-qwq.y*awa.x);
    }
    else{
        cout<<"No\n";
        return;
    }
    if(awa.x){
        if((X-B*qwq.x)%awa.x==0){
            A=(X-B*qwq.x)/awa.x;
        }
        else{
            cout<<"No\n";
            return;
        }
    }
    else{
        if((Y-B*qwq.y)%awa.y==0){
            A=(Y-B*qwq.y)/awa.y;
        }
        else{
            cout<<"No\n";
            return;
        }
    }
    pii vxy=(pY-pX),vxz=(pZ-pX);
    if(qY==qX+vxy&&qZ==qX+vxz){
        cout<<"Yes\n";
        return;
    }
    if(qY==qX+vxy&&qZ==qY-vxz){
        cout<<"Yes\n";
        return;
    }
    if(qY==qX-vxz&&qZ==qY+vxy){
        cout<<"Yes\n";
        return;
    }
    if(qY==qX-vxz&&qZ==qX-vxy){
        cout<<"Yes\n";
        return;
    }
    if(qZ==qX-vxy&&qY==qZ+vxz){
        cout<<"Yes\n";
        return;
    }
    if(qZ==qX+vxz&&qY==qZ-vxy){
        cout<<"Yes\n";
        return;
    }
    cout<<"No\n";
}
signed main(){
    cin.tie(0),cout.tie(0);ios::sync_with_stdio(false);
    cin>>T;while(T--) Solve();
    return 0;
}