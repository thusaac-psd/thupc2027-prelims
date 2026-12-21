#include<bits/stdc++.h>
#define ll long long
#define fi first
#define se second
#define pii pair<int,int>
#define pb push_back
#define vec vector<int> 
using namespace std;
const int N=2e5+7;
int T,n;
struct P{
	ll x,y;
}a,b,c,u,v,w;
inline P trans(P a,P b,P c){
	return (P){b.x+c.x-a.x,b.y+c.y-a.y};
}
inline P s(P a,P b){
	return (P){b.x-a.x,b.y-a.y};
}
inline P m(P a){
	return (P){-a.x,-a.y};
}
inline bool eq(P x,P y){
	return x.x==y.x&&x.y==y.y;
}
inline bool check(P e,P e_){
	P f=s(u,v),f_=s(u,w);
	if(eq(f,e)&&(eq(f_,e_)||eq(f_,s(e,e_)))||
	eq(f,m(e_))&&(eq(f_,s(e,e_))||eq(f_,m(e)))||
	eq(f,s(e_,e))&&(eq(f_,e_)||eq(f_,m(e)))) return 1;
	return 0;
}
inline bool pd(P e,P e_,P x){
	ll tmp=x.x*e.y-e.x*x.y,tmp_=e_.x*e.y-e.x*e_.y;
	if(abs(tmp)%abs(tmp_)) return 0;
	ll b=tmp/tmp_;
	swap(e,e_);
	tmp=x.x*e.y-e.x*x.y,tmp_=e_.x*e.y-e.x*e_.y;
	if(abs(tmp)%abs(tmp_)) return 0;
	ll a=tmp/tmp_;
	return (abs(a-b)%3==0);
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>T;
	while(T--){
		cin>>a.x>>a.y>>b.x>>b.y>>c.x>>c.y;
		cin>>u.x>>u.y>>v.x>>v.y>>w.x>>w.y;
		if(!check(s(a,b),s(a,c))) cout<<"No\n";
		else if(!pd(s(a,b),s(a,c),s(a,u))) cout<<"No\n";
		else cout<<"Yes\n";
	}
	return 0;
}
