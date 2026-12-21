#include <bits/stdc++.h>
using namespace std;
#define int long long
struct node{
	int tp,x,y,z;
};
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0); 
	int t; cin>>t;
	while (t--){
		int n; cin>>n;
		map <int,vector <int>> vc;
		for (int i=1; i<=n; i++){
			int x; cin>>x;
			vc[x].push_back(i);
		}
		bool err=0;
		vector <node> ans;
		while (vc.size()&&!(vc.size()==1&&(vc.begin()->second).size()==1)){
			vector<int> tmp=(vc.begin()->second);
			int D=(vc.begin()->first); vc.erase(vc.begin());
			sort(tmp.begin(),tmp.end());
			if (tmp.size()==1){
				err=1;
			}
			else{
				if (tmp.size()%2==1){
					int z=tmp.back(); tmp.pop_back();
					int y=tmp.back(); tmp.pop_back();
					int x=tmp.back(); tmp.pop_back();
					ans.push_back({3,x,y,z});
					vc[D*3].push_back(x);
				}
				if (tmp.size()>=6&&vc[D*3].size()==1){
					for (int _=1; _<=2; _++){
						int z=tmp.back(); tmp.pop_back();
						int y=tmp.back(); tmp.pop_back();
						int x=tmp.back(); tmp.pop_back();
						ans.push_back({3,x,y,z});
						vc[D*3].push_back(x);
					}
					
				}
				while (tmp.size()){
					int y=tmp.back(); tmp.pop_back();
					int x=tmp.back(); tmp.pop_back();
					ans.push_back({2,x,y,0});
					vc[D*2].push_back(x);
				}
			}
		}
		if (err){
			cout<<"No\n";
		}
		else{
			cout<<"Yes\n";
			cout<<ans.size()<<"\n";
			for (auto x:ans){
				if (x.tp==2) cout<<2<<" "<<x.x<<" "<<x.y<<"\n";
				else cout<<3<<" "<<x.x<<" "<<x.y<<" "<<x.z<<"\n";
			}
		}
	}
}