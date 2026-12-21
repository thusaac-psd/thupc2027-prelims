#include<bits/stdc++.h>
using namespace std;
#define ll long long
#define ull unsigned ll
const int N=1e5+5;
int n,s[N],d[N];
struct node{int l,r;};
vector<node>res;
int g(int n) { return n ^ (n >> 1); }
int main(){
	scanf("%d",&n);
	for(int i=1;i<n;++i){
		int k=g(i),h=g(i)^g(i-1);
		for(int j=0;j<30;++j)
			if((h>>j)&1){
				if((k>>j)&1)s[j]=i+1;
				else res.push_back({s[j],i});
			}
		if(i==n-1){
			for(int j=0;j<30;++j)
				if((k>>j)&1)res.push_back({s[j],n});
		}
	}
	fflush(stdout);
	cout<<(int)res.size()<<endl;
	for(auto x : res)
		cout<<x.l<<' '<<x.r<<endl;
	fflush(stdout);
	for(auto x : res){
		char c;
		cin>>c;
		fflush(stdout);
		if(c=='1')d[x.l]++,d[x.r+1]--;
		else d[1]++,d[x.l]--,d[x.r+1]++;
	}
	for(int i=1;i<=n;++i){
		d[i]+=d[i-1];
		if(d[i]==(int)res.size()){
			cout<<i<<endl;
			fflush(stdout);
			return 0;
		}
	}
	assert(0);
	return 0;
}