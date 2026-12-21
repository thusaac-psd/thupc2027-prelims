#include<bits/stdc++.h>
using namespace std;
#define ffor(i,j,k) for(int i=(j);i<=(k);i++)
#define rfor(i,j,k) for(int i=(k);i>=(j);i--)
#define ll long long
#define ull unsigned ll
#define pii pair<int,int>
#define pll pair<ll,ll>
#define umap unordered_map 
#define pq priority_queue
#define pb push_back
#define pf push_front
#define pob pop_back 
#define pof pop_front
#define vec vector 
#define sta stack 
#define que queue 
#define deq deque
#define fi first 
#define se second
#define fr front 
#define ba back
#define __ " "
#define gc getchar
#define file(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
template<typename T>
void read(T &x){
    x=0;ll f=1;char c=gc();
    while(!isdigit(c)){
        if(c == '-'){
            f = -f;
        }
        c=gc();
    }while(isdigit(c)){
        x = x*10 + c - '0';
        c=gc();
    }
    x*=f;
}
template<typename T,typename ...A>
void read(T &x,A &...t){
    read(x);read(t...);
}
#define i128 __int128_t
struct V{
    i128 x,y;
    V operator+(const V &v)const{
        return V{x+v.x,y+v.y};
    }V operator-(const V &v)const{
        return V{x-v.x,y-v.y};
    }
    i128 operator*(const V &v)const{//chaji
        return v.y*x - v.x*y;
    }
    bool operator<(const V &v)const{
        if(x == v.x)return y<v.y;
        return x<v.x;
    }
};
struct P{
    ll x,y;
};
V calc(P p1,P p2){
    return V{p1.x-p2.x,p1.y-p2.y};
}
void solve(){
    P p1,p2,p3;
    cin>>p1.x>>p1.y>>p2.x>>p2.y>>p3.x>>p3.y;

    set<V>s1,s2;
    s1.insert(calc(p1,p2));
    s1.insert(calc(p2,p3));
    s1.insert(calc(p3,p1));

    P q1,q2,q3;
    cin>>q1.x>>q1.y>>q2.x>>q2.y>>q3.x>>q3.y;
    s2.insert(calc(q1,q2));
    s2.insert(calc(q2,q3));
    s2.insert(calc(q3,q1));
    if(s1.size()!=s2.size()){
        cout<<"No"<<endl;
        return ;
    }
    auto i = s1.begin(),j = s2.begin();
    for(;i!=s1.end();i++,j++){
        if((*i).x != (*j).x || (*i).y != (*j).y){
            cout<<"No"<<endl;
            return ;
        }
    }
    
    V x = calc(p2,p1),y = calc(p3,p1);
    V mudi = calc(q1,p1);

    i128 chk = x*y,x2 = mudi * y,x3 = x*mudi;

    if(x2 % chk != x3 % chk || x2%chk != 0){
        cout<<"No"<<endl;
        return ;
    }
    i128 a = x2/chk,b = x3/chk;
    if((a-b+3)%3==0){cout<<"Yes"<<endl;}
    else{
        cout<<"No"<<endl;
    }



}

int main(){
    ios::sync_with_stdio(0);cin.tie(0);
    int T=1;
    cin>>T;
    while(T--){
        solve();
    }
    return 0;
}