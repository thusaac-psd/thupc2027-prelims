#include<bits/stdc++.h>
using namespace std;
int n,m;
const int nn=1e5+5;
int ss[nn];
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+m-1<<endl;
	}
	cout.flush();
	string s;
	cin>>s;
	s=" "+s;
	int l=-1,r=INT_MAX;
	for(int i=1;i<=m;i++){
		int nwl=i,nwr=i+m-1;
		if(s[i]=='1'){
			l=max(l,nwl);
			r=min(r,nwr);
		}
		else{
			ss[nwl]++;
			ss[nwr+1]--;
		}
	}
	if(l==-1) cout<<n<<endl;
	else{
//		cout<<l<<" "<<r<<endl;
		for(int i=1;i<=n;i++) ss[i]+=ss[i-1];
		for(int i=l;i<=r;i++){
//			cout<<ss[i]<<" ";
			if(ss[i]==0){
				cout<<i<<endl;
				break;
			}
		}
	}
		cout.flush();
	return 0;
}