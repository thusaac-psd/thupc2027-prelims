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
			/*
			int tmp=v.size();
			while(!(tmp&1))tmp>>=1;
			while(!(tmp%3))tmp/=3;
			if(tmp!=1){
				cout<<"No\n";
				break;
			}
			*/
			mp.erase(it);
			int c=v.size(),p=0;
			while(c){
				if(c==4){
					ans[++cnt]={2,v[p],v[p+1]};
					mp[val<<1].push_back(min(v[p],v[p+1]));
					p+=2,c-=2;
				}else if(c>=3){
					ans[++cnt]={3,v[p],v[p+1],v[p+2]};
					mp[val*3].push_back(min({v[p],v[p+1],v[p+2]}));
					p+=3,c-=3;
				}else if(c==2){
					ans[++cnt]={2,v[p],v[p+1]};
					mp[val<<1].push_back(min(v[p],v[p+1]));
					p+=2,c-=2; 
				}else break;
			}
		}
	}
	return 0;
}