#include<bits/stdc++.h>
using namespace std;
#define int long long
int sum,T,n,a[200010],cnt[200010],use1[200010],use2[200010];
vector<int>v,d;
bool check(int x){
	int pos=lower_bound(d.begin(),d.end(),x)-d.begin();
	if(pos==(long long)d.size()||d[pos]!=x)return false;
	return true;
}
int Find(int x){
	int pos=lower_bound(v.begin(),v.end(),x)-v.begin();
	if(pos<(long long)v.size()&&v[pos]==x)return pos;
	return (long long)v.size();
}
queue<int>q[200010];
struct node{
	int k;
	vector<int>id;
};
vector<node>ans;
void Clear(){
	for(int i=0;i<(long long)v.size();i++){
		use1[i]=use2[i]=0;
		cnt[i]=0;
		while(!q[i].empty())q[i].pop();
	}
	v.clear();
	ans.clear();
	sum=0;
}
bool has_later_producer(int t,int cur){
	if(t%2==0){
		int p=t/2;
		if(p>cur){
			int r=Find(p);
			if(r<(long long)v.size()&&v[r]==p&&cnt[r]>0)return true;
		}
	}
	if(t%3==0){
		int p=t/3;
		if(p>cur){
			int r=Find(p);
			if(r<(long long)v.size()&&v[r]==p&&cnt[r]>0)return true;
		}
	}
	return false;
}
void solve(){
	Clear();
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i],sum+=a[i];
	for(int i=1;i<=n;i++){
		if(sum%a[i]||!check(sum/a[i])){
			cout<<"No\n";
			return;
		}
	}
	for(int i=0;i<(long long)d.size();i++){
		if(d[i]>sum)break;
		if(sum%d[i]==0)v.push_back(sum/d[i]);
	}
	sort(v.begin(),v.end());
	v.erase(unique(v.begin(),v.end()),v.end());
	for(int i=1;i<=n;i++){
		int pos=Find(a[i]);
		if(pos==(long long)v.size()||v[pos]!=a[i]){
			cout<<"No\n";
			return;
		}
		cnt[pos]++;
	}
	for(int i=1;i<=n;i++)q[Find(a[i])].push(i);
	for(int i=0;i<(long long)v.size();i++){
		if(v[i]>=sum)break;
		int pos=Find(v[i]);
		if(cnt[pos]==0)continue;
		if(cnt[pos]==1){
			cout<<"No\n";
			return;
		}
		int pos2=Find(v[i]*2),pos3=Find(v[i]*3);
		bool flag2=0,flag3=0,awa=0;
		int ans1=-1,ans2=-1;
		if(pos2!=(long long)v.size()&&v[pos2]==v[i]*2)flag2=1;
		if(pos3!=(long long)v.size()&&v[pos3]==v[i]*3)flag3=1;
		if(!flag2&&!flag3){
			cout<<"No\n";
			return;
		}
		if(flag2&&flag3){
			int qwq=2*cnt[pos]%3;
			for(int x=cnt[pos]/2/1*1;x>=qwq;x-=3){ // 从大到小优先多做二合一
				if((cnt[pos]-2*x)%3)continue;
				int y=(cnt[pos]-2*x)/3;
				if(y<0)continue;
				bool flag=1;
				if(v[pos2]<sum&&cnt[pos2]+x==1&&!has_later_producer(v[pos2],v[i]))flag=0;
				if(v[pos3]<sum&&cnt[pos3]+y==1&&!has_later_producer(v[pos3],v[i]))flag=0;
				if(flag){
					ans1=x,ans2=y;
					awa=1;
					break;
				}
			}
		}
		else if(flag2){
			if(cnt[pos]%2){
				cout<<"No\n";
				return;
			}
			bool flag=1;
			if(v[pos2]<sum&&cnt[pos2]+cnt[pos]/2==1&&!has_later_producer(v[pos2],v[i]))flag=0;
			if(flag){
				ans1=cnt[pos]/2;
				ans2=0;
				awa=1;
			}
		}
		else{
			if(cnt[pos]%3){
				cout<<"No\n";
				return;
			}
			bool flag=1;
			if(v[pos3]<sum&&cnt[pos3]+cnt[pos]/3==1&&!has_later_producer(v[pos3],v[i]))flag=0;
			if(flag){
				ans1=0;
				ans2=cnt[pos]/3;
				awa=1;
			}
		}
		if(!awa){
			cout<<"No\n";
			return;
		}
		use1[i]=ans1;
		use2[i]=ans2;
		if(flag2)cnt[pos2]+=ans1;
		if(flag3)cnt[pos3]+=ans2;
	}
	int rt=Find(sum);
	if(rt==(long long)v.size()||cnt[rt]!=1){
		cout<<"No\n";
		return;
	}
	for(int i=0;i<(long long)v.size();i++){
		if(v[i]==sum)break;
		int pos2=Find(2*v[i]);
		int pos3=Find(3*v[i]);
		if(pos2!=(long long)v.size()&&v[pos2]==v[i]*2)
			for(int j=0;j<use1[i];j++){
				if((long long)q[i].size()<2){
					cout<<"No\n";
					return;
				}
				int tmp1=q[i].front();q[i].pop();
				int tmp2=q[i].front();q[i].pop();
				int qwq=min(tmp1,tmp2);
				ans.push_back({2,{tmp1,tmp2}});
				q[pos2].push(qwq);
			}
		if(pos3!=(long long)v.size()&&v[pos3]==v[i]*3)
			for(int j=0;j<use2[i];j++){
				if((long long)q[i].size()<3){
					cout<<"No\n";
					return;
				}
				int tmp1=q[i].front();q[i].pop();
				int tmp2=q[i].front();q[i].pop();
				int tmp3=q[i].front();q[i].pop();
				int qwq=min({tmp1,tmp2,tmp3});
				ans.push_back({3,{tmp1,tmp2,tmp3}});
				q[pos3].push(qwq);
			}
	}
	if((long long)q[rt].size()!=1){
		cout<<"No\n";
		return;
	}
	cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto x:ans){
		cout<<x.k<<" ";
		for(auto y:x.id)cout<<y<<" ";
		cout<<"\n";
	}
}
signed main(){
	for(int i=1;i<=1000000000000000000ll;i*=2){
		for(int j=1;j<=1000000000000000000ll;j*=3){
			if(i>1000000000000000000ll/j)break;
			d.push_back(i*j);
		}
	}
	sort(d.begin(),d.end());
	cin>>T;
	while(T--)solve();
	return 0;
}