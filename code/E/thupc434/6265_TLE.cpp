#include<bits/stdc++.h>
typedef long long ll;
const ll N=1e6+5,mod=1e9+7,inf=(1ll<<60);
using namespace std;
ll n0,n,m;
ll z[N];
struct ques{
	ll l,r;
	bool ans;
	void init(ll x,ll y){
		l=x,r=y;
	}
	void get_ans(){
		cout<<l<<' '<<min(r,n0)<<endl;
		char tmp;
		cin>>tmp;
		ans=tmp-'0';
	} 
}q[N];
inline ll l_(ll x){
	x--;
	for(int i=1;i<50;i++){
		if(x<(1ll<<i)) return i;
	}
} 
//_ _ _ _ _ _ _ _
//[     ]
//    [     ]
//      [ ]
//  [         ]   
int main(){
	cin>>n0,n=(1ll<<(l_(n0)));
	q[++m].init(1,(n>>1));
	ll l=(n>>1),r=l+1;
	while(l!=1) q[++m].init(l,r),l--,r++;
	cout<<m<<endl;
	for(int i=1;i<=m;i++) q[i].get_ans() ;
	for(int i=1;i<=m;i++){
		if(q[i].ans){
			z[1]++,z[q[i].l]--,z[q[i].r+1]++;
		}else{
			z[q[i].l]++,z[q[i].r+1]--;
		}
	}
	for(int i=1;i<=n;i++) z[i]+=z[i-1];
	for(int i=1;i<=n;i++) if(!z[i]) cout<<i;
	
}
