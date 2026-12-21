#include<bits/stdc++.h>
#define ll __int128
#define mdd 998244353
using namespace std;//use https://hourai.nanani-fan.club/
struct v2{   // 二维向量
  ll x, y;
};
bool operator ==(v2 a, v2 b){
  return a.x == b.x && a.y == b.y;
}
v2 operator +(v2 a, v2 b){
  return {a.x + b.x, a.y + b.y}; }
v2 operator -(v2 a, v2 b){
  return {a.x - b.x, a.y - b.y}; }
v2 operator *(v2 a, ll w){
  return {a.x * w, a.y * w}; }
v2 operator /(v2 a, ll w){
  return {a.x / w, a.y / w}; }
ll operator *(v2 a, v2 b){  // 叉乘，b > a 为负
  return a.x * b.y - a.y * b.x; }
ll operator %(v2 a, v2 b){  // 点乘
  return a.x * b.x + a.y * b.y; }
ll abss(ll x)
{
    return x>0?x:-x;
}
long long n,t;
ll m;
long long a1,a2,a3,a4,a5,a6;
v2 p1,p2,p3,q1,q2,q3,r1,r2,r3,v,v0;
int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cin>>t;
    v0.x=v0.y=0; 
    for(int ii=1;ii<=t;ii++)
    {
        cin>>a1>>a2>>a3>>a4>>a5>>a6;
        p1.x=a1;p1.y=a2;p2.x=a3;p2.y=a4;p3.x=a5;p3.y=a6;
        cin>>a1>>a2>>a3>>a4>>a5>>a6;
        q1.x=a1;q1.y=a2;q2.x=a3;q2.y=a4;q3.x=a5;q3.y=a6;
        if(p1-p2==q1-q2&&p1-p3==q1-q3)
        {
            r1=p1;r2=p2;r3=p3;
        }
        else if(p1-(p1+p3-p2)==q1-q2&&p1-p3==q1-q3)
        {
            r1=p1;r2=(p1+p3-p2);r3=p3;
        }
        else if(p1-p2==q1-q2&&p1-(p1+p2-p3)==q1-q3)
        {
            r1=p1;r2=p2;r3=(p1+p2-p3);
        }
        else if((p2+p3-p1)-p2==q1-q2&&(p2+p3-p1)-p3==q1-q3)
        {
            r1=(p2+p3-p1);r2=p2;r3=p3;
        }
        else if(p2-p3==q1-q2&&(p2+p3-p1)-p3==q1-q3)
        {
            r1=p1;r2=p1+p3-p2;r3=p1+r2-p3;
        }
        else if((p2+p3-p1)-p2==q1-q2&&p3-p2==q1-q3)
        {
            r1=p1;r3=p1+p2-p3;r2=p1+r3-p2;
        }
        else {cout<<"No\n";continue;}
        p1=r2+r3-r1*2;p2=r1+r3-r2*2;p3=r1+r2-r3*2;v=q1-r1;
        m=__gcd(__gcd(abss(p1*p2),abss(p2*p3)),abss(p3*p1));
        if(abss(p1*v)%m==0&&abss(p2*v)%m==0&&abss(p3*v)%m==0)cout<<"Yes\n";else cout<<"No\n";
    }
    return 0;
}