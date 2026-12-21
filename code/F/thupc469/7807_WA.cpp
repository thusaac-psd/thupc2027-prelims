#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define i1 __int128
#define fr(i,x,n) for(int i=x;i<=n;i++)
#define rf(i,n,x) for(int i=n;i>=x;i--)
#define int ll
const int N=1e6+10,p=998244353;
struct wind{
	ll x;
	int id;
}a[N];
bool cmp(wind a,wind b){
	return a.x<b.x;
}
struct ride{
	int x,a,b,c;
};
vector<ride>ans;
map<int,vector<int>>mp;
void zc(int x,int a,int b,int c,int o){
	if(x==2){
		if(a>b)swap(a,b);
	}else{
		vector<int>v;
		v.push_back(a);
		v.push_back(b);
		v.push_back(c);
		sort(v.begin(),v.end());
		a=v[0],b=v[1],c=v[2];
	}
	ans.push_back({x,a,b,c});
	mp[o*x].push_back(a);
}
void man(){
	ans.clear();
	mp.clear();
	int n;
	cin>>n;
	fr(i,1,n){
		cin>>a[i].x;
		a[i].id=i;
	}
//	sort(a+1,a+n+1,cmp);
	for(int i=1;i<=n;i++){
		mp[a[i].x].push_back(i);
	}
	int k=0;
	for(auto i:mp){
		int c=i.second.size();
		if(c==1){
			k++;
			continue;
		}
		if(c&1){
			zc(3,i.second[0],i.second[1],i.second[2],i.first);
			c-=3;
			if(mp[i.first*3].size()==1&&c>=6){
				zc(3,i.second[3],i.second[4],i.second[5],i.first);
				c-=3;
				zc(3,i.second[7],i.second[8],i.second[9],i.first);
				c-=3;
				for(int j=9;j<i.second.size();j+=2)zc(2,i.second[j],i.second[j+1],0,i.first);
			}else{
				for(int j=3;j<i.second.size();j+=2)zc(2,i.second[j],i.second[j+1],0,i.first);
			}
		}else{
			for(int j=0;j<i.second.size();j+=2)zc(2,i.second[j],i.second[j+1],0,i.first);
		}
	}
	if(k>1){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n"<<ans.size()<<"\n";
	for(auto i:ans){
		cout<<i.x<<" ";
		if(i.x==2)cout<<i.a<<" "<<i.b<<"\n";
		else cout<<i.a<<" "<<i.b<<" "<<i.c<<"\n";
	}
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T=1;
	cin>>T;
	while(T--)man();
	return 0;
}