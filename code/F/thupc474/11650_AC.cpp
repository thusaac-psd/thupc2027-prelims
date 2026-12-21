#include<bits/stdc++.h>
using namespace std;
long long _,n,m,a[200001],nd[65];
vector<int> mp[65][65];
vector<int> ans[200001];
int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	cin>>_;
	while(_--){
		cin>>n;
		long long fl=1,sum=0,cnt=0;
		m=0;
		for(int i=0;i<=60;i++){
			nd[i]=0;
			for(int j=0;j<=44;j++){
				mp[i][j].clear();
			}
		}
		for(int i=1;i<=n;i++){
			cin>>a[i];
			ans[i].clear();
			sum+=a[i];
			long long ii=a[i],x=0,y=0;
			while(ii%2==0)x++,ii/=2;
			while(ii%3==0)y++,ii/=3;
			if(ii!=m&&m){
				fl=0;
			}
			m=ii;
			a[i]/=m;
			mp[x][y].push_back(i);
		}
		sum/=m;
		for(int i=1;i<=n;i++){
			if(sum%a[i]){
				fl=0;
				break;
			}
		}
		if(fl==0){
			cout<<"No\n";
			continue;
		}
		long long x=0,y=0,ii=sum;
		while(ii%2==0)x++,ii/=2;
		while(ii%3==0)y++,ii/=3;
		if(ii!=1){
			cout<<"No\n";
			continue;
		}
		for(int i=0;i<x;i++){
			nd[y+1]=0;
			for(int j=y;j>=0;j--){
				long long c=mp[i][j].size();
				nd[j]=max(0LL,3LL*nd[j+1]-c);
				if((c+nd[j]-3*nd[j+1])%2){
					nd[j]++;
				}
			}
			if(nd[0]){
				fl=0;
				break;
			}
			for(int j=0;j<=y;j++){
				long long c=mp[i][j].size();
				long long k=nd[j+1];
				if((c-k)%2)k++;
				if(3*k>c||(j==y&&k)){
					fl=0;
					break;
				}
				for(int l=1;l<=k;l++){
					int u=mp[i][j].back();
					mp[i][j].pop_back();
					int v=mp[i][j].back();
					mp[i][j].pop_back();
					int w=mp[i][j].back();
					mp[i][j].pop_back();
					ans[++cnt]={u,v,w};
					mp[i][j+1].push_back(min({u,v,w}));
				}
				while(mp[i][j].size()){
					int u=mp[i][j].back();
					mp[i][j].pop_back();
					int v=mp[i][j].back();
					mp[i][j].pop_back();
					ans[++cnt]={u,v};
					mp[i+1][j].push_back(min(u,v));
				}
			}
			if(fl==0)break;
		}
		if(fl==0){
			cout<<"No\n";
			continue;
		}
		for(int i=0;i<y;i++){
			if(mp[x][i].size()%3){
				fl=0;
				break;
			}
			while(mp[x][i].size()){
				int u=mp[x][i].back();
				mp[x][i].pop_back();
				int v=mp[x][i].back();
				mp[x][i].pop_back();
				int w=mp[x][i].back();
				mp[x][i].pop_back();
				ans[++cnt]={u,v,w};
				mp[x][i+1].push_back(min({u,v,w}));
			}
		}
		if(fl==0||mp[x][y].size()!=1){
			cout<<"No\n";
			continue;
		}
		cout<<"Yes\n";
		cout<<cnt<<"\n";
		for(int i=1;i<=cnt;i++){
			cout<<ans[i].size()<<" ";
			for(auto x:ans[i]){
				cout<<x<<" ";
			}
			cout<<"\n";
		}
	}
}