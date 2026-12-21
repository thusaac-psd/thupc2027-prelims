#include<bits/stdc++.h>
using namespace std;
#define int long long
int n,diff[1000005];
vector<pair<int,int> > v,ans;
stack<pair<int,int> > stk;
void update(int l,int r){
	if(l>r) return;
	diff[l]++,diff[r+1]--;
}
signed main(){
	// freopen("A.in","r",stdin);
	// freopen("A.out","w",stdout);
	// ios::sync_with_stdio(0);
	// cin.tie(0);
	// cout.tie(0);
	cin>>n;int N=n;
	if(n%2==1) n++;
	stk.push({1,n});
	while(1){
		while(!stk.empty()&&stk.top().first==stk.top().second) stk.pop();
		if(stk.size()==1){
			auto p=stk.top();stk.pop();
			int l=p.first,r=p.second;
			int mid=l+r>>1;
			if((r-l+1)%4==2) mid+=(r-l+1!=2);
			stk.push({mid+1,r}),stk.push({l,mid}),ans.push_back({l,mid});
			// cout<<l<<' '<<mid<<' '<<mid+1<<' '<<r<<'\n';
			// return 0;
			// else stk.push({mid+2,r}),stk.push({l,mid+1}),ans.push_back({l,mid+1});
			continue;
		}
		if(!stk.size()) break;
		auto p=stk.top();stk.pop();
		auto P=stk.top();stk.pop();
		int l=p.first,r=p.second,L=P.first,R=P.second;
		int mid=(l+r)>>1,MID=(L+R)>>1;
		if((r-l+1)%4==2) mid-=(r-l+1!=2);
		if((R-L+1)%4==2) MID+=(R-L+1!=2);
		// cout<<l<<' '<<mid<<' '<<r<<' '<<L<<' '<<MID<<' '<<R;
		// return 0;
		// if((r-l+1)%4==0&&(R-L+1)%4==0){
			stk.push({MID+1,R}),stk.push({L,MID}),stk.push({mid+1,r}),stk.push({l,mid});
			ans.push_back({mid+1,MID});
		// }
		// else if((r-l+1)%4==0){
		// 	stk.push({MID+2,R}),stk.push({L,mid+1}),stk.push({mid+1,r}),stk.push({l,mid+1});
		// }
	}
	cout<<ans.size()<<endl;
	for(auto [l,r]:ans) cout<<l<<' '<<min(r,N)<<endl;
	string s;
	cin>>s;
	for(int i=0; i<ans.size(); i++){
		int l=ans[i].first,r=ans[i].second;
		if(s[i]=='1') update(1,l-1),update(r+1,n);
		else update(l,r);
	}
	for(int i=1; i<=n; i++) diff[i]+=diff[i-1];
	for(int i=1; i<=n; i++) if(diff[i]==0){cout<<i;cout.flush();return 0;}
	return 0;
}