#include<bits/stdc++.h>
#define int long long
#define pii pair<int,int>
using namespace std;
char buf[1<<20],*ip1,*ip2;
#define gc() (ip1==ip2&&(ip2=(ip1=buf)+fread(buf,1,1<<20,stdin)),ip1==ip2?EOF:*ip1++)
inline int read(){
	int k=0,f=1;char c=gc();
	for(;!isdigit(c);c=gc()) if(c=='-') f=-1;
	for(;isdigit(c);c=gc()) k=(k<<1)+(k<<3)+(c^48);
	return k*f; 
}
struct vec{
	int x,y;
	vec operator +(const vec& w)const{return {x+w.x,y+w.y};}
	vec operator -(const vec& w)const{return {x-w.x,y-w.y};}
	vec operator *(const int& w)const{return {w*x,w*y};}
	bool operator ==(const vec& w)const{return x==w.x&&y==w.y;}
	bool operator <(const vec& w)const{return (pii){x,y}<(pii){w.x,w.y};}
}p1,p2,p3,q1,q2,q3;
multiset<vec> mp,mq;
inline int cross(vec a,vec b){return a.x*b.y-a.y*b.x;}
bool check(vec u,vec v,vec t){
	int det=cross(u,v);
	if(det!=0) return (cross(t,v)%det==0&&cross(u,t)%det==0);
	if(cross(u,t)!=0||cross(t,v)!=0) return 0;
	if(u.x||v.x) return t.x%__gcd(u.x,v.x)==0;
	if(u.y||v.y) return t.y%__gcd(u.y,v.y)==0;
	return t.x==0&&t.y==0;
}
void solve(){
	p1={read(),read()},p2={read(),read()},p3={read(),read()};
	q1={read(),read()},q2={read(),read()},q3={read(),read()};
	vec u=p3*2-p1-p2,v=p2*2-p1-p3;
	mp.clear();mq.clear();
	mp.insert(p2-p1),mp.insert(p3-p2),mp.insert(p1-p3);
	mq.insert(q2-q1),mq.insert(q3-q2),mq.insert(q1-q3);
	if(mp!=mq){
		cout<<"No\n";
		return;
	}
	bool ans=check(u,v,q1-p1)&&check(u,v,q2-p2)&&check(u,v,q3-p3);
	cout<<(ans?"Yes\n":"No\n");
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int T=read();
	while(T--) solve();
	return 0;
}