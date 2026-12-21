#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef double db;
typedef signed long long ll; 
const int N=1e5+5,mod=998244353;
const ll inf=1LL<<43; //1e13

int n,tot;
char ch;
pair<int,int> ans[N];

inline bool check(int l,int r){
	ans[++tot]={l,r};
	cout.flush();
	cin>>ch;
	if(ch=='0') return false;
	return true;
}

int main(){
	cin>>n;
	int l=1,r=n;
	while(l+1<r){
		int mid=(l+r)>>1;
		if((r-mid)>(mid-l+1)){
			if(mid+1<=r&&check(mid+1,r)){
				l=mid+1;
			} else{
				r=mid;
			}
		} else{
			if(l<=mid&&check(l,mid)){
				r=mid;
			} else{
				l=mid+1;
			}
		}
	}
	if(l==r){
		cout<<tot<<'\n';
		cout.flush();
		for(int i=1;i<=tot;i++){
			cout<<ans[i].first<<' '<<ans[i].second<<'\n';
			cout.flush();
		}
		cout<<l<<'\n';
		cout.flush();
		return 0;
	}
	bool flag=check(l,l);
	if(flag){
		cout<<tot<<'\n';
		cout.flush();
		for(int i=1;i<=tot;i++){
			cout<<ans[i].first<<' '<<ans[i].second<<'\n';
			cout.flush();
		}		
		cout<<l<<'\n';
		cout.flush();
	} else{
		cout<<tot<<'\n';
		cout.flush();
		for(int i=1;i<=tot;i++){
			cout<<ans[i].first<<' '<<ans[i].second<<'\n';
			cout.flush();
		}
		cout<<r>>'\n';
		cout.flush();
	}
	return 0;
} 