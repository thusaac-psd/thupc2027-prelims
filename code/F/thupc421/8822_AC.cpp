#include<algorithm>
#include<array>
#include<iostream>
#include<vector>
using namespace std;
using ll=long long;
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	int t;
	cin>>t;
	while(t--){
		int n;
		cin>>n;
		vector<ll>a(n);
		ll total=0;
		for(ll&x:a){cin>>x;total+=x;}
		ll core=total;
		int h=0,w=0;
		while(core%2==0){core/=2;++h;}
		while(core%3==0){core/=3;++w;}
		vector<vector<vector<int>>>box(h+1,vector<vector<int>>(w+1));
		vector<array<int,4>>ops;
		bool ok=true;
		for(int id=0;id<n;++id){
			ll x=a[id];int i=0,j=0;
			while(x%2==0){x/=2;++i;}
			while(x%3==0){x/=3;++j;}
			if(x!=core||i>h||j>w)ok=false;
			else box[i][j].push_back(id+1);
		}
		auto merge=[&](int i,int j,int k){
			auto&v=box[i][j];
			array<int,4>op{k,0,0,0};
			for(int p=1;p<=k;++p){op[p]=v.back();v.pop_back();}
			int id=*min_element(op.begin()+1,op.begin()+k+1);
			ops.push_back(op);
			box[i+(k==2)][j+(k==3)].push_back(id);
		};
		for(int i=0;i<h&&ok;++i){
			vector<int>parity(w+2),need(w+2);
			for(int j=0;j<=w;++j)
				parity[j+1]=(parity[j]+(int)box[i][j].size())%2;
			if(parity[w+1]){ok=false;break;}
			for(int j=w;j>=0;--j){
				ll low=max(0LL,3LL*need[j+1]-(ll)box[i][j].size());
				low+=(low%2!=parity[j]);
				if(low>n){ok=false;break;}
				need[j]=(int)low;
			}
			if(!ok||need[0]){ok=false;break;}
			for(int j=0;j<=w;++j){
				for(int z=0;z<need[j+1];++z)merge(i,j,3);
				while(!box[i][j].empty())merge(i,j,2);
			}
		}
		for(int j=0;j<w&&ok;++j){
			if(box[h][j].size()%3)ok=false;
			else while(!box[h][j].empty())merge(h,j,3);
		}
		if(!ok||box[h][w].size()!=1){cout<<"No\n";continue;}
		cout<<"Yes\n"<<ops.size()<<'\n';
		for(auto op:ops){
			cout<<op[0];
			for(int j=1;j<=op[0];++j)cout<<' '<<op[j];
			cout<<'\n';
		}
	}
}