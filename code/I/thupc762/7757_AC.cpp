#include<bits/stdc++.h>
using namespace std;
#define int long long

int solve(){
    int x[3],y[3],X[3],Y[3],l[3],r[3];
    cin>>x[0]>>y[0]>>x[1]>>y[1]>>x[2]>>y[2];
    cin>>X[0]>>Y[0]>>X[1]>>Y[1]>>X[2]>>Y[2];
    array<int,2> a={x[1]-x[0],y[1]-y[0]},b={x[2]-x[0],y[2]-y[0]};
    int D=a[0]*b[1]-a[1]*b[0];
    for(int i=0;i<3;i++){
        l[i]=((X[i]-x[0])*b[1]-b[0]*(Y[i]-y[0]))/D;
        r[i]=(a[0]*(Y[i]-y[0])-(X[i]-x[0])*a[1])/D;
        if(((X[i]-x[0])*b[1]-b[0]*(Y[i]-y[0]))%D) return 0;
        if((a[0]*(Y[i]-y[0])-(X[i]-x[0])*a[1])%D) return 0;
    }
    for(int i=0;i<3;i++){
        if((l[i]-r[i]-i)%3) return 0;
        int nt=(i+1)%3;
        int dx=l[nt]-l[i],dy=r[nt]-r[i];
        if(abs(dx)>1||abs(dy)>1) return 0;
        if(dx==dy) return 0;
    }
    return 1;
}

signed main(){
    int t;
    cin>>t;
    while(t--)
        if(solve()) cout<<"YES"<<endl;
        else cout<<"NO"<<endl;
}
