#include<bits/stdc++.h>
#define rep(i,a,b) for(long long (i)=(a);(i)<=(b);(i)++)
#define req(i,a,b) for(long long (i)=(a);(i)>=(b);(i)--)
#define ll long long
#define ull unsigned ll
using namespace std;
ll T;
ll a[7],b[7],_a[7];
ll tmp[7];
map<tuple<ll,ll,ll,ll>,set<tuple<ll,ll,ll,ll,ll,ll>>> mp;
bool flag;
bool quandeng(){ // 这个是用来测试是否全等
    ll tmp1=b[1]-a[1],tmp2=b[3]-a[3],tmp3=b[5]-a[5];
    if(tmp1==tmp2&&tmp2==tmp3){
        tmp1=b[2]-a[2],tmp2=b[4]-a[4],tmp3=b[6]-a[6];
        if(tmp1==tmp2&&tmp2==tmp3){
            return true;
        }
    }
    return false;
}
bool pingyi(){ // 这些是平移计算
    ll tmpk1=(b[1]-a[1]),tmpk2=(b[2]-a[2]);
    ll tmpx1=(a[1]+a[3]-2*a[5]);
    ll tmpx2=(a[2]+a[4]-2*a[6]);
    ll tmpy1=(a[1]+a[5]-2*a[3]);
    ll tmpy2=(a[2]+a[6]-2*a[4]);
    ll tmpz1=(a[3]+a[5]-2*a[1]);
    ll tmpz2=(a[4]+a[6]-2*a[2]);
    ll delta1=abs(tmpy1*tmpx2-tmpx1*tmpy2); // 这里把b, c用A表示成一个式子
    ll delta2=abs(tmpz1*tmpx2-tmpz2*tmpx1);
    ll delta3=abs(tmpk1*tmpx2-tmpk2*tmpx1);
    if(delta3==0)return true; // 这里就是裴蜀定理
    if(delta1==0&&delta2==0){
        return false;
    }
    if(delta1==0)delta1=delta2;
    if(delta2==0)delta2=delta1;
    ll tmp=__gcd(delta1,delta2);
    return (delta3 % tmp == 0);
}
bool chk(tuple<ll,ll,ll,ll,ll,ll> tmp){ // 这里是用来检查是否可能平行的
    auto [_1,_2,_3,_4,_5,_6]=tmp;
    a[1]=_1,a[2]=_2,a[3]=_3,a[4]=_4,a[5]=_5,a[6]=_6;
    if(quandeng()){
        if(pingyi()){
            return true;
        }
    }
    return false;
}
tuple<ll,ll,ll,ll,ll,ll> calc1(tuple<ll,ll,ll,ll,ll,ll> tmp){ // 改变A
    auto [a,b,c,d,e,f]=tmp;
    a=c+e-a,b=d+f-b;
    return make_tuple(a,b,c,d,e,f);
}
tuple<ll,ll,ll,ll,ll,ll> calc2(tuple<ll,ll,ll,ll,ll,ll> tmp){ // 改变B
    auto [a,b,c,d,e,f]=tmp;
    c=a+e-c,d=b+f-d;
    return make_tuple(a,b,c,d,e,f);
}
tuple<ll,ll,ll,ll,ll,ll> calc3(tuple<ll,ll,ll,ll,ll,ll> tmp){ // 改变C
    auto [a,b,c,d,e,f]=tmp;
    e=a+c-e,f=b+d-f;
    return make_tuple(a,b,c,d,e,f);
}
tuple<ll,ll,ll,ll> _calc(tuple<ll,ll,ll,ll,ll,ll> tmp){
    auto [_1,_2,_3,_4,_5,_6]=tmp;
    return make_tuple(_3-_1,_4-_2,_5-_1,_6-_2);
}
void dfs(tuple<ll,ll,ll,ll,ll,ll> tmp,ll dis){
    // dfs的逻辑大概就是说如果说改图形和原图形平行则结束
    // 否则遍历单纯的变化
    if(mp[_calc(tmp)].size()>=128||mp[_calc(tmp)].count(tmp))return;
    if(chk(tmp)){
        flag=1;
        return;
    }
    mp[_calc(tmp)].emplace(tmp);
    dfs(calc1(tmp),dis+1);
    dfs(calc2(tmp),dis+1);
    dfs(calc3(tmp),dis+1);
}
int main(){
//    freopen("qwq.txt","r",stdin);
    cin>>T;
    while(T--){
        rep(i,1,6)cin>>_a[i];
        rep(i,1,6)cin>>b[i];
        mp.clear(),flag=false;
        auto now=make_tuple(_a[1],_a[2],_a[3],_a[4],_a[5],_a[6]);
        dfs(now,1);
        if(flag)cout<<"Yes\n";
        else cout<<"No\n";
    }
    return 0;
}