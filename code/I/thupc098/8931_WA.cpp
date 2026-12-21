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
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int T;
	cin>>T;
	while(T--){
		cin>>x[1]>>y[1]>>x[2]>>y[2]>>x[3]>>y[3];
		cin>>u[1]>>v[1]>>u[2]>>v[2]>>u[3]>>v[3];
		multiset<int> st1,st2;
		for(int i=1;i<=3;i++){
			for(int j=i+1;j<=3;j++){
				st1.insert((x[i]-x[j])*(x[i]-x[j])+(y[i]-y[j])*(y[i]-y[j]));
				st2.insert((u[i]-u[j])*(u[i]-u[j])+(v[i]-v[j])*(v[i]-v[j]));
			}
		}
		if(st1!=st2){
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
		int g1,g2,g3;
		g1=__gcd(resA.first.x,resA.second.x);
		if(g1 and u[1]%g1!=0){
//			cout<<"Case 1\n";
			cout<<"No\n";
			continue;
		}
		g2=__gcd(resA.first.y,resA.second.y);
		if(g2 and v[1]%g2!=0){
//			cout<<"Case 2\n";
			cout<<"No\n";
			continue;
		}
		g3=__gcd(resA.first.x-resA.first.y,resA.second.x-resA.second.y);
		if(g3 and (u[1]-v[1])%g3!=0){
//			cout<<"Case 2.5\n";
			cout<<"No\n";
			continue;
		}
		delx=x[2],dely=y[2];
		for(int i=1;i<=3;i++){
			x[i]-=delx,y[i]-=dely;
			u[i]-=delx,v[i]-=dely;
		}
		pair<Vec,Vec> resB=fold(2);
		g1=__gcd(resB.first.x,resB.second.x);
		if(g1 and u[2]%g1!=0){
			cout<<"No\n";
			continue;
		}
		g2=__gcd(resB.first.y,resB.second.y);
		if(g2 and v[2]%g2!=0){
			cout<<"No\n";
			continue;
		}
		g3=__gcd(resB.first.x-resB.first.y,resB.second.x-resB.second.y);
		if(g3 and (u[2]-v[2])%g3!=0){
			cout<<"No\n";
			continue;
		}
		
		delx=x[3],dely=y[3];
		for(int i=1;i<=3;i++){
			x[i]-=delx,y[i]-=dely;
			u[i]-=delx,v[i]-=dely;
		}
		pair<Vec,Vec> resC=fold(3);
		g1=__gcd(resC.first.x,resC.second.x);
		if(g1 and u[3]%g1!=0){
			cout<<"No\n";
			continue;
		}
		g2=__gcd(resC.first.y,resC.second.y);
		if(g2 and v[3]%g2!=0){
			cout<<"No\n";
			continue;
		}
		g3=__gcd(resC.first.x-resC.first.y,resC.second.x-resC.second.y);
		if(g3 and (u[3]-v[3])%g3!=0){
			cout<<"No\n";
			continue;
		}
		
		cout<<"Yes\n";
	}
}