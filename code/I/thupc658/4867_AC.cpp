#include<bits/stdc++.h>
using namespace std;
using ll=long long;
#define all(x) (x).begin(),(x).end()
template<typename T>
struct Complex:complex<T>{
	explicit Complex(T x=T(),T y=T()):complex<T>(x,y){}
	Complex(const complex<T> &c):complex<T>(c){}
};
using pt=Complex<ll>;
ll dot(pt a,pt b){return a.real()*b.real()+a.imag()*b.imag();} // 点积
ll cross(pt a,pt b){return a.real()*b.imag()-a.imag()*b.real();} // 叉积
ll orient(pt a,pt b,pt c){return cross(b-a,c-a);} // 判断 c 在 a, b 的哪一侧
void read(pt &a){
    static int x,y;
    cin>>x>>y;
    a=pt(x,y);
}
pt a,b,c;
// int calc(pt p){
//     ll x=orient(a,b,p);
//     if(x%orient(a,b,c))return 0;
//     x/=orient(a,b,c);
//     ll y=orient(c,a,p);
//     if(y%orient(c,a,b))return 0;
//     y/=orient(c,a,b);
//     x&=1,y&=1;
//     if(x==y)return 1;
//     else if(x)return 3;
//     else return 2;
// }
bool work(){
    read(a),read(b),read(c);
    pt u[3];
    ll x[3],y[3];
    for(int i=0;i<3;i++)read(u[i]);
    for(int i=0;i<3;i++){
        x[i]=orient(c,a,u[i]);
        if(x[i]%orient(c,a,b))return 0;
        x[i]/=orient(c,a,b);
        y[i]=orient(a,b,u[i]);
        if(y[i]%orient(a,b,c))return 0;
        y[i]/=orient(a,b,c);
        // cerr<<x[i]<<' '<<y[i]<<endl;
        if((x[i]-y[i]-i)%3)return 0;
    }
    for(int i=0;i<3;i++){
        int dx=x[(i+1)%3]-x[i],dy=y[(i+1)%3]-y[i];
        if(!((dx==0&&dy==-1)||(dx==1&&dy==0)||(dx==-1&&dy==1)))return 0;
    }
    return 1;
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int T;
    for(cin>>T;T--;)cout<<(work()?"Yes":"No")<<'\n';
    return 0;
}