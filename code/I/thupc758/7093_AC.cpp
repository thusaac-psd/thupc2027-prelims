#include<bits/stdc++.h>
#define ll __int128
using namespace std;
const ll inf=0x3f3f3f3f3f3f3f3f;
struct node{//点/向量 
	ll x,y;
	node(){
		
	}
	node(ll vx,ll vy){
		x=vx;
		y=vy;
	}
}A[4],B[4];
node v12,v13;
int p[4];
void solvef(ll t1,ll t2,ll t3,ll t4,ll t5,ll t6,ll&a,ll&b){//解方程组 
	ll tmp1=t3*t4-t1*t6;
	ll tmp2=t2*t4-t1*t5;
	if(tmp2==0||tmp1%tmp2!=0){
		a=b=inf;
		return;
	}
	b=tmp1/tmp2;
	if(!t1){
		swap(t1,t4);
		swap(t2,t5);
		swap(t3,t6);
	}
	a=(t3-t2*b);
	if(a%t1){
		a=b=inf;
		return;
	}
	a/=t1;
}
int getcol(ll x,ll y){
	ll a,b;
	solvef(v12.x,v13.x,x-A[1].x,v12.y,v13.y,y-A[1].y,a,b);
	if(a==inf||b==inf)return -1;
	int tp=((a-b)%3+3)%3;
	if(tp==0)return 1;
	else if(tp==1)return 2;
	else return 3; 
}
bool smcol(){
	for(int i=1;i<=3;i++){
		if(getcol(A[i].x,A[i].y)!=getcol(B[i].x,B[i].y)){
			return 0;
		}
	}
	return 1;
}
ll getin(){
	long long x;
	cin>>x;
	return x;
}
void solve(){
	for(int i=1;i<=3;i++){
		//cin>>A[i].x>>A[i].y;
		A[i].x=getin();
		A[i].y=getin();
	}
	for(int i=1;i<=3;i++){
		//cin>>B[i].x>>B[i].y;
		B[i].x=getin();
		B[i].y=getin();
	}
	v12=node(A[2].x-A[1].x,A[2].y-A[1].y);
	v13=node(A[3].x-A[1].x,A[3].y-A[1].y);
	for(int i=1;i<=3;i++)p[i]=i;
	do{
		bool ok=1;//先判断是否为平移
		node dtv=node(B[p[1]].x-A[1].x,B[p[1]].y-A[1].y);
		for(int i=2;i<=3;i++){
			node tmp=node(B[p[i]].x-A[i].x,B[p[i]].y-A[i].y);
			if(tmp.x!=dtv.x||tmp.y!=dtv.y){
				ok=0;
				break;
			}
		}
		if(ok&&smcol()){
			cout<<"Yes\n";
			return;
		}
		ok=1;//部分平移 
		dtv=node(B[p[1]].x-A[1].x,B[p[1]].y-A[1].y);
		for(int i=2;i<=2;i++){
			node tmp=node(B[p[i]].x-A[i].x,B[p[i]].y-A[i].y);
			if(tmp.x!=dtv.x||tmp.y!=dtv.y){
				ok=0;
				break;
			}
		}
		if(ok){
			node vt3(A[3].x+dtv.x,A[3].y+dtv.y);
			if(vt3.x+B[p[3]].x==B[p[1]].x+B[p[2]].x&&
			vt3.y+B[p[3]].y==B[p[1]].y+B[p[2]].y&&smcol()){
				cout<<"Yes\n";
				return;
			}
		}
	}while(next_permutation(p+1,p+3+1));
	cout<<"No\n";
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	int tt;
	cin>>tt;
	while(tt--)solve();
	return 0;
}