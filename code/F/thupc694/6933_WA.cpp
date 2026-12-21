#include<bits/stdc++.h>
using namespace std;
const int N=2*1e5+5;
typedef long long ll;
struct node{
	ll sum;
	ll x;
	ll y;
	ll z;
}res[N];
ll t,n,ans,a[N];
map<ll,vector<ll> > mp;
bool pd;
int main(){
	scanf("%lld",&t);
	while(t--){
		scanf("%lld",&n);
		mp.clear();
		for(int i=1;i<=n;i++){
			scanf("%lld",&a[i]);
			mp[a[i]].push_back(i);
		}
		ans=0;
		pd=1;
		while(1){
			if(mp.size()==1&&mp.begin()->second.size()==1)
				break;
			ll w=mp.begin()->first;
//			cout<<w<<" ";
			vector<ll> v=mp.begin()->second;
			ll m=v.size();
//			cout<<m<<" ";
			if(m==1){
				printf("No\n");
				pd=0;
				break;
			}
			mp.erase(mp.begin());
			if(m%2==1){
				ll x=v.back();
				v.pop_back();
				ll y=v.back();
				v.pop_back();
				ll z=v.back();
				v.pop_back();
				res[++ans]={3,x,y,z};
				mp[w*3].push_back(min(x,min(y,z)));
			}
			m=v.size();
			while(m){
				ll x=v.back();
				v.pop_back();
				ll y=v.back();
				v.pop_back();
				res[++ans]={2,x,y,0};
				mp[w*2].push_back(min(x,y));
				m=v.size();
//				cout<<m<<" ";
			}
//			cout<<res[ans].sum<<" "<<res[ans].x<<" "<<res[ans].y<<" "<<res[ans].z<<"\n";
		}
		if(pd){
			printf("Yes\n");
			printf("%lld\n",ans);
			for(int i=1;i<=ans;i++){
				if(res[i].sum==2){
					printf("2 %lld %lld\n",res[i].x,res[i].y);
				}
				else{
					printf("3 %lld %lld %lld\n",res[i].x,res[i].y,res[i].z);
				}
			}
		}
	}
}