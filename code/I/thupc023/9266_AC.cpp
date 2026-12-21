#include<bits/stdc++.h>
#define ll long long
#define tm wsnl
#define move wkqnl
using namespace std;
const int N=200;
const int inf=2e9;
struct vec{
	ll x,y;
	void in(){
		cin>>x>>y;
	}
	void print(){
		cout<<"("<<x<<","<<y<<")";
	}
}a[5],b[5];
int id[5];
vec operator -(vec x,vec y){
	return (vec){x.x-y.x,x.y-y.y};
}
ll operator *(vec x,vec y){
	return 1ll*x.x*y.y-1ll*x.y*y.x;
}
bool operator == (vec a,vec b){
	return a.x==b.x&&a.y==b.y;
}
ll move(){
	if((a[0]-b[id[0]])==(a[1]-b[id[1]])&&(a[0]-b[id[0]])==(a[2]-b[id[2]]));
	else return inf;
	vec L=b[id[0]]-a[0];
	vec A=a[2]-a[0],B=a[1]-a[2];
	if((L*A)%(B*A)!=0)return inf;
	if((L*B)%(A*B)!=0)return inf;
	return (L*A)/(B*A)+(L*B)/(A*B);
}
int t[3];
bool rot(ll s){
	s=(s%3+3)%3;
	if(s==0)t[0]=0,t[1]=1,t[2]=2;
	else if(s==1)t[0]=2,t[1]=0,t[2]=1;
	else t[0]=1,t[1]=2,t[2]=0;
	return t[0]==id[0]&&t[1]==id[1]&&t[2]==id[2];
}
bool chk(){
	id[0]=0,id[1]=1,id[2]=2;
	for(int i=1;i<=6;i++){
		//cout<<"ERR "<<id[0]<<" "<<id[1]<<" "<<id[2]<<endl; 
		ll res;
		res=move();
		//cout<<"MV "<<0<<" "<<2<<" "<<res<<endl;
		if(res!=inf){
			if(rot(res))return 1;
		}
		next_permutation(id,id+3);
	}
	return 0;
}
void cg(int x){
	ll s1=a[0].x+a[1].x+a[2].x;
	ll s2=a[0].y+a[1].y+a[2].y;
	a[x].x=s1-2*a[x].x;
	a[x].y=s2-2*a[x].y;
}
void solve(){
	for(int i=0;i<3;i++)a[i].in();
	for(int i=0;i<3;i++)b[i].in();
	bool flag=0;
	flag|=chk();
	cg(0);flag|=chk();cg(0);
	cg(1);flag|=chk();cg(1);
	cg(2);flag|=chk();cg(2);
	if(flag)cout<<"Yes\n";
	else cout<<"No\n";
}
int main(){
	//freopen("machine.in","r",stdin);
	//freopen("machine.out","w",stdout);
	ios::sync_with_stdio(false);
	//cin.tie(0);cout.tie(0);
	int T;cin>>T;
	while(T--)solve();
	return 0;
}