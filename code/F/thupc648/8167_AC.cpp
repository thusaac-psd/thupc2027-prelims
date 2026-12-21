#include<bits/stdc++.h>
using namespace std;
const int M=2e5+5;
#define int long long
vector<int> cnt[105][105];
int _2c[105],_3c[105],m2,m3;
int n,a[M],s2,s3;
vector<array<int,4> > an;
vector<int> tmp;
int cons(int i2,int i3){
	// cout<<"cons "<<i2<<" "<<i3<<"\n";
	if(i2<0||i3<0)return 0;
	int res;
	if(cnt[i2][i3].size())return res=cnt[i2][i3].back(),cnt[i2][i3].pop_back(),res;
	for(int i=0;i<=i2;i++)if(cnt[i][i3].size()){
		int I1=cons(i2-1,i3);
		if(!I1)return 0;
		int I2=cons(i2-1,i3);
		if(!I2)return 0;
		an.push_back({2,min(I1,I2),max(I1,I2),0});
		I1=min(I1,I2);
		return I1;
	}
	int I1=cons(i2,i3-1);
	if(!I1)return 0;
	int I2=cons(i2,i3-1);
	if(!I2)return 0;
	int I3=cons(i2,i3-1);
	if(!I3)return 0;
	tmp.clear(),tmp.push_back(I1),tmp.push_back(I2),tmp.push_back(I3);
	sort(tmp.begin(),tmp.end());
	an.push_back({3,tmp[0],tmp[1],tmp[2]});
	I1=min({I1,I2,I3});
	return I1;
}
inline void solve(){
	cin>>n;
	int GCD=0,sum=0;
	for(int i=1;i<=n;i++)cin>>a[i],GCD=__gcd(GCD,a[i]),sum+=a[i];
	for(int i=0;i<=64;i++)_2c[i]=_3c[i]=0;
	for(int i=0;i<=m2;i++)for(int j=0;j<=m3;j++)cnt[i][j].clear();
	m2=0,m3=0;
	for(int i=1;i<=n;i++){
		int _2=0,_3=0,now=a[i]/GCD;
		while(!(now&1))_2++,now/=2;
		while(now%3==0)_3++,now/=3;
		_3c[_3]++,_2c[_2]++,cnt[_2][_3].push_back(i);
		m2=max(m2,_2);
		m3=max(m3,_3);
		if(now!=1){
			cout<<"No\n";
			return;
		}
	}s2=0,s3=0;
	int now=sum/GCD;
	while(!(now&1))s2++,now/=2;
	while(now%3==0)s3++,now/=3;
	if(now!=1){
		cout<<"No\n";
		return;
	}
	if(s2<m2||s3<m3){
		cout<<"No\n";
		return;
	}
	if(!cons(s2,s3)){
		cout<<"No\n";
		an.clear();
		return;
	}
	cout<<"Yes\n";
	cout<<an.size()<<'\n';
	for(auto p:an){
		if(p[0]==3){
			cout<<p[0]<<" "<<p[1]<<" "<<p[2]<<" "<<p[3]<<"\n";
		}else cout<<p[0]<<" "<<p[1]<<' '<<p[2]<<"\n";
	}
	an.clear();
	return;
}
signed main(){
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	int T;
	cin>>T;
	while(T--)solve();
	return 0;
}