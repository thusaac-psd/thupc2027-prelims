#include <bits/stdc++.h>
using namespace std;
int n,mid;
vector<pair<int,int> >ans;
int len;
string s;
int main(){
	cin>>n;
	mid=n/2+1;
	ans.emplace_back(mid,n);
	for(int i=2;i<mid;i++){
		ans.emplace_back(i,mid+i-2);
	}
	if(n%2){
		ans.emplace_back(n,n);
	}
	len=ans.size();
	cout<<len<<endl;
	for(auto tmp:ans){
		cout<<tmp.first<<' '<<tmp.second<<endl;
	}
	cin>>s;
	if(s[0]=='0'){
		for(int i=1;i<len;i++){
			if(s[i]=='0'){
				cout<<i<<endl;
				return 0;
			}
		}
		cout<<mid-1<<endl;
		return 0;
	}
	if(n%2){
		for(int i=1;i<len-1;i++){
			if(s[i]=='1'){
				cout<<mid+i-1<<endl;
				return 0;
			}
		}
		if(s[len-1]=='1'){
			cout<<n<<endl;
		}
		else{
			cout<<n-1<<endl;
		}
		return 0;
	}
	else{
		for(int i=1;i<len;i++){
			if(s[i]=='1'){
				cout<<mid+i-1<<endl;
				return 0;
			}
		}
		cout<<n<<endl;
		return 0;
	}
	return 0;
}