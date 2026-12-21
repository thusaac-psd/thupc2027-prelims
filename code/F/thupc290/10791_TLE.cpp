#include <bits/stdc++.h>
using namespace std;
#define int long long
const int INF=0x3f3f3f3f;
const int N=2e5+5;
struct node{
	int val,id;
	friend bool operator <(const node &a,const node &b){
		return a.val>b.val;
	}
} a[N];
map<int,int> mp;
map<int,vector<int> > mq;
int sum,cur;
struct merge{
	int typ,val,cnt;//将cnt个val中的元素typ个一组合成 
} M[N];
bool flag;
void output(int x){
	cout<<M[x].typ<<' '<<M[x].val<<' '<<M[x].cnt<<'\n';
}
void dfs(int val){
	// cout<<val<<'\n';
	if (val==sum){
		flag=1;
		return;
	}
	int cnt=mp[val];
	for (int i=0;3*i<=cnt;i++){
		if ((cnt-3*i)%2==0){
			if ((cnt-3*i)/2>0) mp[2*val]+=(cnt-3*i)/2;
			if (i>0) mp[3*val]+=i;
			M[cur+1]={2,val,cnt-3*i};
			M[cur+2]={3,val,3*i};
			// output(cur+1);
			// output(cur+2);
			cur+=2;
			dfs((*mp.upper_bound(val)).first);
			if (flag) return;
			cur-=2;
			mp[2*val]-=(cnt-3*i)/2;
			mp[3*val]-=i;
		}
	}
}
inline void work(){
	mp.clear(),mq.clear();
	int n;
	cin>>n;
	sum=0;
	for (int i=1;i<=n;i++){
		cin>>a[i].val;
		mq[a[i].val].push_back(i);
		sum+=a[i].val;
		a[i].id=i;
	}
	sort(a+1,a+n+1);
	int tem=sum;
	while (tem%2==0) tem/=2;
	while (tem%3==0) tem/=3;
	for (int i=1;i<=n;i++){
		if (a[i].val%tem!=0){
			cout<<"No"<<'\n';
			return;
		}
	}
	mp.clear();
	for (int i=1;i<=n;i++){
		if (a[i].val!=a[i-1].val){
			mp[a[i].val]=1;
		}
		else{
			mp[a[i].val]++;
		}
	}
	cur=0;
	flag=0;
	dfs(a[n].val);
	if (!flag){
		cout<<"No"<<'\n';
		return;
	}
	cout<<"Yes"<<'\n';
	int cntt=0;
	for (int i=1;i<=cur;i++) if(M[i].typ==M[i].cnt) cntt++;
	cout<<cntt<<endl;
	for (int i=1;i<=cur;i++) if(M[i].typ==M[i].cnt){
		if(M[i].typ==3){
			int t=0x3f3f3f3f;
			cout<<3<<' '<<mq[M[i].val].back()<<' ',t=min(t,mq[M[i].val].back()),mq[M[i].val].pop_back();
			cout<<mq[M[i].val].back()<<' ',t=min(t,mq[M[i].val].back()),mq[M[i].val].pop_back();
			cout<<mq[M[i].val].back()<<endl,t=min(t,mq[M[i].val].back()),mq[M[i].val].pop_back();
			mq[3*M[i].val].push_back(t);
		}else{
			int t=0x3f3f3f3f;
			cout<<2<<' '<<mq[M[i].val].back()<<' ',t=min(t,mq[M[i].val].back()),mq[M[i].val].pop_back();
			cout<<mq[M[i].val].back()<<endl,t=min(t,mq[M[i].val].back()),mq[M[i].val].pop_back();
			mq[2*M[i].val].push_back(t);
		}
		// cout<<M[i].typ<<' '<<M[i].val<<' '<<M[i].cnt<<'\n';
	}
}

signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	int q;
	cin>>q;
	while (q--){
		work();
	}
	return 0;
}