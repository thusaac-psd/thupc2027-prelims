#include <bits/stdc++.h>
using namespace std;
#define ll long long
#define pb push_back
#define vi vector<int>
#define F first
#define S second
const int N = 2e5+10;
map<ll,vi>v;map<ll,ll>num,sum,m;
int n;ll a[N];map<ll,bool>in;
priority_queue<ll>q;
vector<vi>ans;bool flag=0;
ll pw2[80],pw3[80];
void merge(ll now,int ct)
{
	if(!flag||(int)v[now].size()<ct)return flag=false,void();
	vi e;e.clear();
	while(ct--){
		e.pb(v[now].back());
		v[now].pop_back();
	}sort(e.begin(),e.end());
	v[now*(int)e.size()].pb(e[0]);
	ans.pb(e);return;
}
void solve()
{
	v.clear();num.clear();sum.clear();m.clear();
	while(!q.empty())q.pop();in.clear();ans.clear();flag=1;
	cin>>n;ll s=0;
	for(int i=0;i<n;i++)cin>>a[i],s+=a[i],v[a[i]].pb(i+1);
	for(int i=0;i<n;i++)
	{
		num[a[i]]++;in[a[i]]=0;
		int cnt2=0,cnt3=0;ll c2=1,c3=1;
		if(s%a[i]!=0)flag=0;
		while(s/a[i]%c2==0)c2*=2,cnt2++;
		while(s/a[i]%c3==0)c3*=3,cnt3++;
		for(int j=0;j<cnt2;j++)
			for(int k=0;k<cnt3;k++)
				sum[pw2[j]*pw3[k]*a[i]]+=a[i];
	}
	q.push(s);in[s]=1;m[s]=1;
	while(!q.empty())
	{
		ll now=q.top();q.pop();
		if(!m[now])continue;ll M=m[now];
		if(now%2!=0&&now%3!=0){flag=0;break;}
		else if(now%2==0&&now%3==0){
			ll cur=M*now;
			ll tmp=(num[now/2]+1)/2;
			m[now/2]+=tmp*2-num[now/2];M-=tmp;
			tmp=(num[now/3]+2)/3;
			m[now/3]+=tmp*3-num[now/3];M-=tmp;
			if(M<0){flag=0;break;}
			if(M*now==sum[now/2]-m[now/2]*now/2)m[now/2]+=M*2;
			else if(m[now]*now==sum[now/3]-m[now/3]*now/3)m[now/3]+=M*3;
		}else if(now%2==0){
			m[now/2]+=M*2-num[now/2];
		}else if(now%3==0){
			m[now/3]+=M*3-num[now/3];
		}
		if(m[now/2]&&!in[now/2])q.push(now/2),in[now/2]=1;
		if(m[now/3]&&!in[now/3])q.push(now/3),in[now/3]=1;
	}
	for(map<ll,bool>::iterator it=in.begin();it!=in.end();it++){
		ll now=it->F;//cout<<now<<" "<<m[now*2]<<" "<<(int)v[now].size()<<"?\n";
		while(m[now*2]&&!v[now].empty()){
			m[now*2]--;
			merge(now,2);
		}while(m[now*3]&&!v[now].empty()){
			m[now*3]--;
			merge(now,3);
		}
	}
	if(flag)cout<<"Yes\n";else{
		cout<<"No\n";return;
	}
	cout<<(int)ans.size()<<"\n";
	for(auto i:ans)
	{
		cout<<(int)i.size()<<" ";
		for(auto j:i)
		{
			cout<<j<<" ";
		}cout<<"\n";
	}
	return;
}
int main(){
	cin.tie(0),cout.tie(0);
	ios::sync_with_stdio(0);
	pw2[0]=pw3[0]=1;
	for(int i=1;i<=60;i++)pw2[i]=pw2[i-1]*2;
	for(int i=1;i<=38;i++)pw3[i]=pw3[i-1]*3;
	int T;cin>>T;
	while(T--)solve();
	return 0;
}