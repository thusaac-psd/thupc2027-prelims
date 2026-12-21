#include<bits/stdc++.h>
using namespace std;
using ll=long long;
using ldb=long double;
using db=double;
using i128=__int128;
using uint=unsigned int;
using ull=unsigned long long;
const int N=10;
ll x[N];
ll y[N];
ll u[N];
ll v[N];
ll dx[N];
ll dy[N];
pair<ll,ll> p[N];
int ansop;
void T_read(){
	cin>>x[1]>>y[1]>>x[2]>>y[2]>>x[3]>>y[3];
	cin>>u[1]>>v[1]>>u[2]>>v[2]>>u[3]>>v[3];
    return ;
}
bool check__(pair<ll,ll> op){
	if(op.first==0){
		if(dx[1]!=0||dx[2]!=0||dx[3]!=0){
			return false;
		}
	} 
	if(op.second==0){
		if(dy[1]!=0||dy[2]!=0||dy[3]!=0){
			return false;
		}
	} 
	if(op.first!=0){
		if((dx[1]%op.first+op.first)%op.first!=0){
			return false;
		}
		if((dx[2]%op.first+op.first)%op.first!=0){
			return false;
		}
		if((dx[3]%op.first+op.first)%op.first!=0){
			return false;
		}
	}
	if(op.second!=0){
		if((dy[1]%op.second+op.second)%op.second!=0){
			return false;
		}
		if((dy[2]%op.second+op.second)%op.second!=0){
			return false;
		}
		if((dy[3]%op.second+op.second)%op.second!=0){
			return false;
		}
	}
	if(op.first==0&&op.second==0){
		return true;
	}
	else if(op.first==0){
		if(dx[1]/op.first==dx[2]/op.first&&dx[1]/op.first==dx[3]/op.first){
			return true;
		}
	}
	else if(op.second==0){
		if(dy[1]/op.second==dy[2]/op.second&&dy[1]/op.second==dy[3]/op.second){
			return true;
		}
	}
	else{
		if(dx[1]/op.first==dx[2]/op.first&&dx[1]/op.first==dx[3]/op.first&&dx[1]/op.first==dy[1]/op.second&&dx[1]/op.first==dy[2]/op.second&&dx[1]/op.first==dy[3]/op.second){
			return true;
		}
	}
	return false;
}
bool check(){
	pair<ll,ll> op;
	op.first=p[1].first-p[2].first;
	op.second=p[1].second-p[2].second;
	if(check__(op)){
		return true;
	}
	op.first=p[2].first-p[3].first;
	op.second=p[2].second-p[3].second;
	if(check__(op)){
		return true;
	}
	op.first=p[3].first-p[1].first;
	op.second=p[3].second-p[1].second;
	if(check__(op)){
		return true;
	}
	return false;
}
void dfs(int OOO){
	if(ansop){
		return ;
	}
	if(OOO==3){
		return ;
	}
	u[1]=u[2]+u[3]-u[1];
	v[1]=v[2]+v[3]-v[1];
	for(ll i=1;i<=3;i++){
		dx[i]=x[i]-u[i];
		dy[i]=y[i]-v[i];
	}
	if(check()){
		ansop=1;
		return  ;
	}
	dfs(OOO+1);
	u[1]=u[2]+u[3]-u[1];
	v[1]=v[2]+v[3]-v[1];
	
	u[2]=u[1]+u[3]-u[2];
	v[2]=v[1]+v[3]-v[2];
	for(ll i=1;i<=3;i++){
		dx[i]=x[i]-u[i];
		dy[i]=y[i]-v[i];
	}
	dfs(OOO+1);
	u[2]=u[1]+u[3]-u[2];
	v[2]=v[1]+v[3]-v[2];
	
	u[3]=u[1]+u[2]-u[3];
	v[3]=v[1]+v[2]-v[3];
	for(ll i=1;i<=3;i++){
		dx[i]=x[i]-u[i];
		dy[i]=y[i]-v[i];
	}
	dfs(OOO+1);
	u[3]=u[1]+u[2]-u[3];
	v[3]=v[1]+v[2]-v[3];
}
void T_solve(){
	ansop=0;
	for(ll i=1;i<=3;i++){
		p[i].first=x[i%3+1]-x[i];
		p[i].second=y[i%3+1]-y[i];
	}
	for(ll i=1;i<=3;i++){
		dx[i]=x[i]-u[i];
		dy[i]=y[i]-v[i];
	}
	if(check()){
		cout<<"Yes"<<'\n';
		return ;
	} 
	dfs(0);
	if(ansop){
		cout<<"Yes"<<'\n';
		return ;
	}
	cout<<"No"<<'\n';
	return ;
}
void T_clear(){
	return ;
}
int main(){
//	freopen("a.in","r",stdin);
//	freopen("a.out","w",stdout);
//	ios::sync_with_stdio(0);
//	cin.tie(0);
	int T;
	T=1;
	cin>>T;
	while(T--){
		T_read();
		T_solve();
		T_clear();
	}
	return 0;
}
/*
0 10 0 9 1 9
0 10 0 9 1 9
*/