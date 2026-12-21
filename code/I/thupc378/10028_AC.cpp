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
pair<ll,ll> eyycfc(i128 a_1,i128 b_1,i128 v_1,i128 a_2,i128 b_2,i128 v_2){
	i128 opx=a_1*v_2-a_2*v_1;
	i128 opy=a_1*b_2-a_2*b_1;
//	cout<<(ll)opx<<" "<<(ll)opy<<'\n';
//	assert(opy!=0);	
	if((opx%opy+opy)%opy!=0){
		return {-1e18,-1e18};
	}
	i128 opz; 
//	assert(a_1!=0);
	if(a_1==0){
		opz=v_2-b_2*opx/opy;
		if((opz%a_2+a_2)%a_2!=0){
			return {-1e18,-1e18};
		}
		return {opz/a_2,opx/opy};
	}
	else{
		opz=v_1-b_1*opx/opy;
		if((opz%a_1+a_1)%a_1!=0){
			return {-1e18,-1e18};
		}
		return {opz/a_1,opx/opy};
	}
}
bool check__(pair<ll,ll> op,pair<ll,ll> opx){
	pair<ll,ll> AA,BB,CC;
	AA=eyycfc(op.first,opx.first,dx[1],op.second,opx.second,dy[1]);
	BB=eyycfc(op.first,opx.first,dx[2],op.second,opx.second,dy[2]);
	CC=eyycfc(op.first,opx.first,dx[3],op.second,opx.second,dy[3]);
//	cout<<op.first<<" "<<opx.first<<" "<<dx[1]<<" "<<op.second<<" "<<opx.second<<" "<<dy[1]<<'\n';
//	cout<<AA.first<<" "<<AA.second<<" "<<BB.first<<" "<<BB.second<<" "<<CC.first<<" "<<CC.second<<'\n'<<'\n';
	if(AA==BB&&AA==CC&&AA.first!=-1e18){
		return true;
	}
	return false;
}
bool check(){
	pair<ll,ll> op;
	pair<ll,ll> opx;
	op.first=p[1].first-p[2].first;
	op.second=p[1].second-p[2].second;
	opx.first=p[2].first-p[3].first;
	opx.second=p[2].second-p[3].second;
	if(check__(op,opx)){
		return true;
	}
	op.first=p[2].first-p[3].first;
	op.second=p[2].second-p[3].second;
	opx.first=p[3].first-p[1].first;
	opx.second=p[3].second-p[1].second;
	if(check__(op,opx)){
		return true;
	}
	op.first=p[3].first-p[1].first;
	op.second=p[3].second-p[1].second;
	opx.first=p[1].first-p[2].first;
	opx.second=p[1].second-p[2].second;
	if(check__(op,opx)){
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