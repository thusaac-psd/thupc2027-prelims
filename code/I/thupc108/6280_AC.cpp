#include<bits/stdc++.h>
using namespace std;
#define MAXN 100500
typedef long long ll;
typedef long double ld;
//L6~L48 code source:https://github.com/rotcar07/geo.h/blob/main/geo.h
int sgn(ll a){return a<0?-1:(a>0?1:0);}
int sgn(int a){return a<0?-1:(a>0?1:0);}
template<typename _type,typename _prt>
struct _vec{
    _type x,y;
    _vec(_type _x=0, _type _y=0):x(_x),y(_y){}
    template<typename T,typename TT>_vec(_vec<T,TT> x):x(x.x),y(x.y){}
    _vec operator+(const _vec&o)const{return {x+o.x,y+o.y};}
    _vec operator-(const _vec&o)const{return {x-o.x,y-o.y};}
    _vec operator-()const{return _vec(-x,-y);}
    _prt operator*(const _vec&o)const{return _prt(x)*o.x+_prt(y)*o.y;}
    _prt operator^(const _vec&o)const{return _prt(x)*o.y-_prt(y)*o.x;}
    
    _prt len2()const{return _prt(x)*x+_prt(y)*y;}
    ld len()const{return sqrt(len2());}
    ld arg()const{return atan2(y,x);}
    
    _vec<ld,ld> inv()const{const ld d=len2();return {x/d,-y/d};}
    _vec<ld,ld> unit()const{const ld d=len();return {x/d,-y/d};}

    _vec operator*(const _type&o)const{return {x*o,y*o};}
    _vec operator/(const _type&o)const{return {x/o,y/o};}

    _vec& operator+=(const _vec&o){return *this=*this+o;}
    _vec& operator-=(const _vec&o){return *this=*this-o;}
    _vec& operator*=(const _type&o){return *this=*this*o;}
    _vec& operator/=(const _type&o){return *this=*this/o;}

    static int cmp(const _vec&a,const _vec&b){int k=sgn(b.x-a.x);return k?k:sgn(b.y-a.y);}
    bool operator<(const _vec&o)const{return cmp(*this,o)>0;}
    bool operator>(const _vec&o)const{return cmp(*this,o)<0;}
    bool operator<=(const _vec&o)const{return cmp(*this,o)>=0;}
    bool operator>=(const _vec&o)const{return cmp(*this,o)<=0;}
    bool operator==(const _vec&o)const{return cmp(*this,o)==0;}
    bool operator!=(const _vec&o)const{return cmp(*this,o);}

    pair<_type,_type> to_pair()const{return {x,y};}
};
using vec=_vec<ll,ll>;
istream&operator>>(istream&is,vec&p){return is>>p.x>>p.y;}
ostream&operator<<(ostream&os,const vec&p){return os<<"("<<p.x<<","<<p.y<<")";}
bool trans(vec b,vec c,vec&x){
    if((x^b)%(c^b)||(x^c)%(b^c)) return 1;
    // cout<<b<<' '<<c<<' '<<x<<" ";
    x=vec((x^c)/(b^c),(x^b)/(c^b));
    // cout<<x<<'\n';
    return 0;
}
// x bxby+y cxby=Xby
// x bybx+y cybx=Ybx
// y(cxby-cybx)=Xby-Ybx
bool check1(vec a,vec b,vec c,vec a1,vec b1,vec c1){
    b-=a,c-=a,a1-=a,b1-=a,c1-=a;
    if(trans(b,c,a1)||trans(b,c,b1)||trans(b,c,c1)) return 0;
    b=vec(1,0),c=vec(0,1),a=vec(0,0);
    vector<vec>v({a1,b1,c1});sort(v.begin(),v.end());
    bool ff=0;
    for(int i=0;i<1;i++){
        bool f=1;
        for(int j=0;j<3;j++)if(i!=j&&(v[i]-v[j]).len2()>1) f=0;
        ff|=f;
    }
    if(!ff) return 0;
    auto ch=[&](vec v){return (v.x-v.y)%3;};
    return !(ch(a1-a)||ch(b1-b)||ch(c1-c));
};
void solve(){
    vec a,b,c;cin>>a>>b>>c;
    vec a1,b1,c1;cin>>a1>>b1>>c1;
    vec d1 = a1+b1-c1;
    cout << ((check1(a,b,c,a1,b1,c1) || check1(a,b,c,a1,b1,d1)) ? "YES" : "NO") << '\n';
}
int main(){
    cin.tie(0),cout.tie(0),ios::sync_with_stdio(0);
    int T;cin >> T;
    while(T--)solve();
}