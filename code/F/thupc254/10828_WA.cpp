#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+5;
int T,n,a[N];
map<int,vector<int>> mp;
vector<int> ans[N];
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cin>>T;
	while(T--){
		cin>>n;
		mp.clear();
		for(int i=1;i<=n;i++){
			cin>>a[i];
			ans[i].clear();
			mp[a[i]].push_back(i);
		}
		int cnt=0;
		while(mp.size()){
			auto it=mp.begin();
			int val=(*it).first;
			vector<int> v=(*it).second;
			if(v.size()==1){
				if(mp.size()==1){
					cout<<"Yes\n";
					cout<<cnt<<"\n";
					assert(cnt<n);
					for(int i=1;i<=cnt;i++){
						for(int j=0;j<ans[i].size();j++){
							cout<<ans[i][j];
							if(j<ans[i].size()-1)cout<<" ";
						}
						cout<<"\n";
					}
					break;
				}
				cout<<"No\n";
				break;
			}
			int tmp=v.size();
			while(!(tmp&1))tmp>>=1;
			while(!(tmp%3))tmp/=3;
			if(tmp!=1){
				cout<<"No\n";
				break;
			}
			mp.erase(it);
			int c=v.size();
			vector<int> tt;
			while(v.size()>1){
				if(!(v.size()&1)){
					int hh=v.size();
					tt.clear();
					for(int g=0;g<hh;g+=2){
						int i=v[g];
						int j=v[g+1];
						ans[++cnt]={2,i,j};
						tt.push_back(min(i,j));
					}
					v=tt;
				}else{
					int hh=v.size();
					tt.clear();
					for(int g=0;g<hh;g+=3){
						int i=v[g];
						int j=v[g+1];
						int k=v[g+2];
						ans[++cnt]={3,i,j,k};
						tt.push_back(min({i,j,k}));
					}
					v=tt;
				}
			}
			mp[val*c].push_back(v[0]);
		}
	}
	return 0;
}