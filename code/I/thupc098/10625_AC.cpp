#include<bits/stdc++.h>
using namespace std;
#define int long long
struct Vec{
	int x,y;
};
int x[4],y[4],u[4],v[4];
int tx[4],ty[4];
pair<Vec,Vec> fold(int i){
	tx[1]=x[1],ty[1]=y[1];
	tx[2]=x[2],ty[2]=y[2];
	tx[3]=x[3],ty[3]=y[3];
	pair<Vec,Vec> res;
	int j=(i==1 ? 2 : 1);
	int k=(i^j);
	res.first={tx[j]+tx[k]-tx[i],ty[j]+ty[k]-ty[i]};
	Vec tmp={tx[i]+tx[k]-tx[j],ty[i]+ty[k]-ty[j]};
	tx[j]=tmp.x,ty[j]=tmp.y;
	res.second={tx[j]+tx[k]-tx[i],ty[j]+ty[k]-ty[i]};
	return res;
}
bool check(){
	multiset<pair<int,int>> st1,st2;
	st1.insert({x[1]-x[2],y[1]-y[2]});
	st1.insert({x[3]-x[1],y[3]-y[1]});
	st1.insert({x[2]-x[3],y[2]-y[3]});
	
	st2.insert({u[1]-u[2],v[1]-v[2]});
	st2.insert({u[3]-u[1],v[3]-v[1]});
	st2.insert({u[2]-u[3],v[2]-v[3]});
	if(st1!=st2) return false;
	
	return true;
}
bool sol(int a,int b,int m,int c,int d,int n){
	if(b*c==a*d or a*d==b*c) return false;
	if((b*n-d*m)%(b*c-a*d)!=0) return false;
	if((a*n-c*m)%(a*d-b*c)!=0) return false;
	return true;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>x[1]>>y[1]>>x[2]>>y[2]>>x[3]>>y[3];
		cin>>u[1]>>v[1]>>u[2]>>v[2]>>u[3]>>v[3];
		
		if(!check()){
			cout<<"No\n";
			continue;
		}
		int delx=x[1],dely=y[1];
		for(int i=1;i<=3;i++){
			x[i]-=delx,y[i]-=dely;
			u[i]-=delx,v[i]-=dely;
		}
		pair<Vec,Vec> resA=fold(1);
//		cout<<"resA : \n";
//		cout<<resA.first.x<<" "<<resA.first.y<<"\n";
//		cout<<resA.second.x<<" "<<resA.second.y<<"\n";
		bool res=sol(resA.first.x,resA.second.x,u[1],
			resA.first.y,resA.second.y,v[1]);
		if(!res){
			cout<<"No\n";
			continue;
		}
		delx=x[2],dely=y[2];
		for(int i=1;i<=3;i++){
			x[i]-=delx,y[i]-=dely;
			u[i]-=delx,v[i]-=dely;
		}
		pair<Vec,Vec> resB=fold(2);
		
		res=sol(resB.first.x,resB.second.x,u[2],
					 resB.first.y,resB.second.y,v[2]);
		if(!res){
			cout<<"No\n";
			continue;
		}
		
		delx=x[3],dely=y[3];
		for(int i=1;i<=3;i++){
			x[i]-=delx,y[i]-=dely;
			u[i]-=delx,v[i]-=dely;
		}
		pair<Vec,Vec> resC=fold(3);
		res=sol(resC.first.x,resC.second.x,u[3],
				resC.first.y,resC.second.y,v[3]);
		if(!res){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
	}
}