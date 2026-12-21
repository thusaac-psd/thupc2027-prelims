#include<bits/stdc++.h>
using namespace std;
#define int long long
#define endl '\n'
int n,a[200001];
int sum=0;
struct node{
	int d;
	vector<int>num;
};
map<int,set<int>>mp;
priority_queue<int,vector<int>,greater<int>>pq;
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	int T;
	cin>>T;
	while(T--){
		sum=0;
		mp.clear();
		while(!pq.empty()) pq.pop();
		cin>>n;
		for(int i=1;i<=n;i++){
			cin>>a[i];
			sum+=a[i];
			mp[a[i]].insert(i); 
		}
		for(auto &[val,nums]:mp) if(!nums.empty()) pq.emplace(val);
		int now=n;
		vector<node>co;
		bool pos=1;
		while(!pq.empty()&&now>1){
			int x=pq.top();
			pq.pop();
			int xn=mp[x].size();
			if(xn==1){
				pos=0;
				break;
			}
			vector<pair<int,int>>choice;
			int max2=-1,max3=-1;
			bool gm=0;
			for(int i=xn/3;i>=0;i--){
				int mod=xn-3*i;
				if(mod%2!=0) continue;
				int j=mod/2;
				if((mp[2*x].size()+j!=1||mp.count(2*x)&&!mp[2*x].empty()||2*x==sum)&&(mp[3*x].size()+i!=1||mp.count(3*x)&&!mp[3*x].empty()||3*x==sum)){
					gm=1;
					choice.emplace_back(j,i);
				} 
			}
			if(!gm){
				pos=0;
				break;
			}
			for(auto [i,j]:choice){
				if((mp[2*x].size()+i)%2==0&&(mp[3*x].size()+j)%2==0){
					max2=i,max3=j;
					break;
				}
			}
			if(max2==-1){
				max2=choice[0].first;
				max3=choice[0].second;
			}
			auto &nums=mp[x];
			for(int i=1;i<=max2;i++){
				int u=*nums.begin();
				nums.erase(nums.begin());
				int v=*nums.begin();
				nums.erase(nums.begin());
				co.push_back({2,{u,v}});
				mp[2*x].insert(u);
				pq.emplace(2*x);
				now--;
			}
			for(int i=1;i<=max3;i++){
				int u=*nums.begin();
				nums.erase(nums.begin());
				int v=*nums.begin();
				nums.erase(nums.begin());
				int w=*nums.begin();
				nums.erase(nums.begin());
				co.push_back({3,{u,v,w}});
				mp[3*x].insert(u);
				pq.emplace(3*x);
				now-=2;
			}
		}
		if(pos&&now==1){
			cout<<"Yes"<<endl;
			cout<<co.size()<<endl;
			for(auto x:co){
				cout<<x.d<<" ";
				for(auto y:x.num) cout<<y<<" ";
				cout<<endl;
			}
			cout<<endl;
		}else{
			cout<<"No"<<endl;
		}
	}
	return 0;
}

