#include<bits/stdc++.h>
using namespace std;
int main(){
//	ios::sync_with_stdio(0);
//	cin.tie(0);cout.tie(0);
	int n;cin>>n;
	cout<<(n+1)/2<<"\n";
	for(int i = 1;i<=(n+1)/2;i++){
		cout<<i<<" "<<i+(n+1)/2-1<<"\n";
	}
	fflush(stdout);
	string t;cin>>t;
//	int L = 1,R = n;
	vector<pair<int,int> >ans;
	ans.push_back({1,n});
	for(int i = 1;i<=(n+1)/2;i++){
		int l = i,r = i+(n+1)/2-1;
		if(t[i-1]=='0'){
			for(int j = 0;j<ans.size();j++){
				if(ans[j].second<=r)ans[j].second = min(ans[j].second,l-1);
				if(ans[j].first>=l)ans[j].first = max(ans[j].first,r+1);
				if(ans[j].first>ans[j].second){
					ans.erase(ans.begin()+j);j--;continue;
				}
			}
		}
		else{
			for(int j = 0;j<ans.size();j++){
				ans[j].second = min(ans[j].second,r);
				ans[j].first = max(ans[j].first,l);
				if(ans[j].first>ans[j].second){
					ans.erase(ans.begin()+j);j--;continue;
				}
			}
		}
	}
	cout<<ans[0].first;fflush(stdout);
	return 0;
}
