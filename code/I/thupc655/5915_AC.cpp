#include<bits/stdc++.h>
using namespace std;
#define pb emplace_back
#define fi first
#define se second
#define mp make_pair
#define pb emplace_back
#define L(i,j,k) for(int i=(j);i<=(k);i++)
typedef long long ll;
/*const int p=998244353;
int qow(ll a,int b){
    a=a%p;
    int as=1;
    for(;b;b>>=1){
        if(b&1)as=(ll)as*a%p;
        a=(ll)a*a%p;
    }
    return as;
}*/
const int N=2e6+100;
int x[3],y[3],u[3],v[3];
ll f,g;
bool cal(int xx1,int yy1,int xx2,int yy2,int X,int Y){
    ll d=(ll)xx2*yy1-(ll)xx1*yy2;
    ll gg=(ll)X*yy1-(ll)Y*xx1;
    ll ff=(ll)Y*xx2-(ll)X*yy2;
    assert(d);
    if(gg%d)return 0;
    if(ff%d)return 0;
    f=ff/d;g=gg/d;
    return 1;
}
ll ff[3],gg[3];
int c(int i){
    return (gg[i]%3+12-ff[i]%3)%3;
}
int main(){
    ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
    int _;cin>>_;   
    while(_--){ 
        L(i,0,2)cin>>x[i]>>y[i];
        L(i,0,2)cin>>u[i]>>v[i],u[i]-=x[0],v[i]-=y[0];
        L(i,1,2)x[i]-=x[0],y[i]-=y[0];
        bool as=1;
        L(i,0,2){
            if(!cal(x[1],y[1],x[2],y[2],u[i],v[i])){
                as=0;break;
            }
            else ff[i]=f,gg[i]=g;
            //cout<<ff[i]<<" "<<gg[i]<<"\n";
        }
        if(as){
            if(c(0)!=0)as=0;
            if(c(1)!=2)as=0;
            if(c(2)!=1)as=0;
            ll mnf=min(min(ff[0],ff[1]),ff[2]);
            ll mxf=max(max(ff[0],ff[1]),ff[2]);
            ll mng=min(min(gg[0],gg[1]),gg[2]);
            ll mxg=max(max(gg[0],gg[1]),gg[2]);
            if(mxf!=mnf+1||mxg!=mng+1)as=0;
        }
        cout<<(as?"YES\n":"NO\n");
    }
    return 0;
}