#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2e5+5;
int T,n,a[N],sum;
map<int,vector<int>>mp;
vector<pair<int,vector<int>>>ans;
void sol(){
	cin>>n;
	ans.clear();mp.clear();sum=0;
	for(int i=1;i<=n;i++){
		cin>>a[i];
		sum+=a[i];
		mp[a[i]].push_back(i);
	}
	for(auto it=mp.begin();it!=mp.end();it++){
		int x=it->first;
		vector<int>val=it->second;
		int num=val.size();
		if(!num)continue;
		if(x==sum){
			cout<<"Yes\n"<<ans.size()<<'\n';
			for(auto op:ans){
				cout<<op.first;
				for(auto idx:op.second)cout<<' '<<idx;
				cout<<'\n';
			}
			break;
		}
		if(num==1){
			cout<<"No\n";
			break;
		}
		bool is2=(sum%(x*2)==0),is3=(sum%(x*3)==0);
		int num2=0,num3=0;
		if(!is2&&!is3){
			cout<<"No\n";
			break;
		}
		if(is2&&is3){
			if(num%3==0){
				num3=num/3;
			}else{
				int tmp=num;
				while(tmp%3!=0){
					tmp-=2;
					num2++;
				}
				num3=tmp/3;
			}
		}else if(is2){
			if(num%2){
				cout<<"No\n";
				break;
			}
			num2=num/2;
		}else{
			if(num%3){
				cout<<"No\n";
				break;
			}
			num3=num/3;
		}
		int idx=0;
		for(int j=0;j<num3;j++){
			int u=val[idx++];
			int v=val[idx++];
			int w=val[idx++];
			if(u>v)swap(u,v);
			if(u>w)swap(u,w);
			if(v>w)swap(v,w);
			ans.push_back({3,{u,v,w}});
			mp[x*3].push_back(u);
		}
		for(int j=0;j<num2;j++){
			int u=val[idx++];
			int v=val[idx++];
			if(u>v)swap(u,v);
			ans.push_back({2,{u,v}});
			mp[x*2].push_back(u);
		}
	}
}
signed main(){
	cin.tie(0);cout.tie(0);ios::sync_with_stdio(0);
	cin>>T;
	while(T--)sol();
	return 0;
}