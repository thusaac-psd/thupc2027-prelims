#include<bits/stdc++.h>
#define ll long long
#define N 200010
using namespace std;
ll T,n,m,k,d,s,x,u,v,w,fl,a[N];
vector<ll>vc[64][64];
vector<array<ll,3>>op;
ll gcd(ll x,ll y){return y?gcd(y,x%y):x;}
void p2(ll i,ll j,ll x){sort(vc[i][j].begin()+x,vc[i][j].begin()+x+2),op.push_back({vc[i][j][x],vc[i][j][x+1],0}),vc[i+1][j].push_back(vc[i][j][x]);}
void p3(ll i,ll j,ll x){sort(vc[i][j].begin()+x,vc[i][j].begin()+x+3),op.push_back({vc[i][j][x],vc[i][j][x+1],vc[i][j][x+2]}),vc[i][j+1].push_back(vc[i][j][x]);}
int main(){
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(cin>>T;T--;){
		cin>>n,d=s=fl=0,op.clear();
		for(ll i=1;i<=n;i++)cin>>a[i],d=gcd(d,a[i]);
		for(ll i=1;i<=n;i++)a[i]/=d,s+=a[i];
		for(m=k=0;~s&1;s>>=1)m++;
		for(;s%3==0;s/=3)k++;
		if(s>1)fl=1;
		for(ll i=0;i<=m;i++)for(ll j=0;j<=k;j++)vc[i][j].clear();
		for(ll i=1;i<=n;i++){
			for(u=v=0,x=a[i];~x&1;x>>=1)u++;
			for(;x%3==0;x/=3)v++;
			if(x>1||u>m||v>k)fl=1;
			vc[u][v].push_back(i);
		}vc[m][k].push_back(0);
		for(ll i=0;i<=m;i++){
			s=0;
			for(ll j=k,p=k;~j;j--,s*=3){
				if(s>vc[i][j].size())s-=vc[i][j].size();
				else{
					for(ll x=vc[i][j].size();s;s-=3,x-=3){
						p3(i,j,x-3);
						for(ll l=0;l<3;l++)vc[i][j].pop_back();
					}
					for(ll l=j+1;l<p;l++){
						for(ll x=0;x<vc[i][l].size();x+=3)p3(i,l,x);
						vc[i][l].clear();
					}s=vc[i][j].size()&1,p=j;
				}
			}
			if(s){fl=1;break;}
			if(i<m)for(ll j=0;j<=k;j++)for(int l=0;l<vc[i][j].size();l+=2)p2(i,j,l);
		}
		if(fl)cout<<"NO\n";
		else{
			cout<<"YES\n"<<op.size()<<"\n";
			for(auto[x,y,z]:op)if(!z)cout<<"2 "<<x<<" "<<y<<"\n";else cout<<"3 "<<x<<" "<<y<<" "<<z<<"\n";
		}
	}
	return 0;
}