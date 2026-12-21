#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	// #ifdef LOCAL
	// assert(freopen("cc.in","r",stdin));
	// assert(freopen("cc.out","w",stdout));
	// #endif
	scanf("%d",&n);
	if(n==2){
		printf("1\n1 1");cout<<endl;
		int x;scanf("%d",&x);
		printf("%d",x?1:2);cout<<endl;
		return 0;
	}
	vector<pair<int,int>> ans;
	ans.emplace_back(1,2);
	for(int i=2;i<n;i+=2){
		ans.emplace_back(i,min(i+2,n-1));
	}
	printf("%d\n",ans.size());
	for(auto [l,r]:ans){
		printf("%d %d",l,r);cout<<endl;
	}
	string s;cin>>s;
	for(int i=0;i<(int)ans.size()-1;++i){
		if(s[i]=='1'&&s[i+1]=='1'){
			return cout<<ans[i].second<<endl,0;
		}
	}
	if(s[0]=='1') return cout<<1<<endl,0;
	for(int i=1;i<(int)ans.size();++i){
		if(s[i]=='1'){
			return cout<<ans[i].first+1<<endl,0;
		}
	}
	cout<<n<<endl;
	cerr<<1.0*clock()/CLOCKS_PER_SEC<<endl;
}