#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
namespace yyh{
	int x1,y1,x2,y2,x3,y3;
	int u1,v1,u2,v2,u3,v3;
	struct node{
		int x1,y1,x2,y2,x3,y3;
	};
	pair<int,int>fan(pair<int,int>x,pair<int,int>y,pair<int,int>z){
		return {x.first+y.first-z.first,x.second+y.second-z.second};
	}
	vector<node>get(node x){
		vector<node>g;
		g.push_back(x);
		for(int i=1;i<=5;i++){
			if(i&1){
				pair<int,int>k=fan({x.x1,x.y1},{x.x3,x.y3},{x.x2,x.y2});
				x.x2=k.first;x.y2=k.second;
				g.push_back(x);
			}else{
				pair<int,int>k=fan({x.x2,x.y2},{x.x3,x.y3},{x.x1,x.y1});
				x.x1=k.first;x.y1=k.second;
				g.push_back(x);
			}
		}
		return g;
	}
	bool check(node x,node y,int t1,int t2){
		if((x.x1-y.x1)%t1!=0||(x.x2-y.x2)%t1!=0||(x.x3-y.x3)%t1!=0)return 0;
		if((x.y1-y.y1)%t2!=0||(x.y2-y.y2)%t2!=0||(x.y3-y.y3)%t2!=0)return 0;
		int k1=(x.x1-y.x1)/t1,k2=(x.y1-y.y1)/t2;
		if(abs(k1)!=abs(k2))return 0;
		if((x.x1-y.x1)/t1!=k1||(x.x2-y.x2)/t1!=k1||(x.x3-y.x3)/t1!=k1)return 0;
		if((x.y1-y.y1)/t2!=k2||(x.y2-y.y2)/t2!=k2||(x.y3-y.y3)/t2!=k2)return 0;
		return 1;
	}
	pair<int,int>calc(node x){
		vector<node>g=get(x);
		node t=g[2];
		pair<int,int>k=fan({t.x1,t.y1},{t.x2,t.y2},{t.x3,t.y3});
		node tt=g[5];
		return {k.first-tt.x3,k.second-tt.y3};
	}
	void solve(){
		cin>>x1>>y1>>x2>>y2>>x3>>y3;
		cin>>u1>>v1>>u2>>v2>>u3>>v3;
		for(int i=1;i<=3;i++){
			swap(x2,x3);
			swap(y2,y3);
			swap(x1,x2);
			swap(y1,y2);
			swap(u2,u3);
			swap(v2,v3);
			swap(u1,u2);
			swap(v1,v2);
			vector<node>g=get((node){x1,y1,x2,y2,x3,y3});
			pair<int,int>del=calc({x1,y1,x2,y2,x3,y3});
			if(del.first==0||del.second==0)continue;
			for(auto t:g)
				if(check(t,{u1,v1,u2,v2,u3,v3},del.first,del.second)){
					cout<<"Yes\n";
					return;
				}
		}
		cout<<"No\n";
	}
	signed main(){
		int t;
		cin>>t;
		while(t--)solve();
		return 0;
	}
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	yyh::main();
	cerr<<"Time: "<<(double)clock()<<"ms";
	return 0;
}
/*
1
0 0 1 0 0 1
1 0 2 0 1 1

*/