#include<bits/stdc++.h>
using namespace std;;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	int n;
	cin>>n;
	if(n==1){
		cout<<1<<endl;
		cout<<"1 1"<<endl;
		string s;
		cin>>s;
		s=' '+s;
		cout<<1<<endl;
		return 0;
	}
	if(n==2){
		cout<<1<<endl;
		cout<<"2 2"<<endl;
		string s;
		cin>>s;
		s=' '+s;
		if(s[1]=='1'){
			cout<<2<<endl;
		}
		else{
			cout<<1<<endl;
		}
		return 0;
	}
	vector<pair<int,int>> ql(1);
	cout<<(n+1)/2<<endl;
	cout<<"2 3"<<endl;
	ql.push_back({2,3});
	if(n&1){
		for(int i=3;i<=n-3;i+=2){
			cout<<i<<' '<<i+2<<endl;
			ql.push_back({i,i+2});
		}
		if(n!=3){
			cout<<n-2<<' '<<n-1<<endl;
			ql.push_back({n-2,n-1});
		}
		cout<<n<<' '<<n<<endl;
		ql.push_back({n,n});
		string s;
		cin>>s;
		int len=s.size();
		s=' '+s;
		int idx=s.find_first_of('1');
		if(idx<0||idx>n){
			cout<<1<<endl;
			return 0;
		}
		if(idx==len){
			cout<<n<<endl;
			return 0;
		}
		if(s[idx+1]=='1'){
			cout<<ql[idx].second<<endl;
			return 0;
		}
		else{
			if(idx==1) cout<<ql[idx].first<<endl;
			else cout<<ql[idx].first+1<<endl;
			return 0;
		}
	}
	else{
		for(int i=3;i<=n;i+=2){
			cout<<i<<' '<<min(i+2,n)<<endl;
			ql.push_back({i,min(i+2,n)});
		}
		string s;
		cin>>s;
		int len=s.size();
		s=' '+s;
		int idx=s.find_first_of('1');
		if(idx<0||idx>n){
			cout<<1<<endl;
			return 0;
		}
		if(idx==len){
			cout<<n<<endl;
			return 0;
		}
		if(s[idx+1]=='1'){
			cout<<ql[idx].second<<endl;
			return 0;
		}
		else{
			if(idx==1) cout<<ql[idx].first<<endl;
			else cout<<ql[idx].first+1<<endl;
			return 0;
		}
	}
}