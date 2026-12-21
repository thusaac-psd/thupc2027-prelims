#include<bits/stdc++.h>
#define int long long
#define PII pair<int,int>
#define fi first
#define se second
using namespace std;
const int N=2e5+5;
int n,a[N],f[N],sum,c2,c3,l;
struct answer{
	int opt,x,y,z;
	void print(){
		cout<<opt<<" "<<x<<" "<<y<<" ";
		if(opt==3)
			cout<<z<<" ";
		cout<<"\n";
	}
};vector<answer>ans;
struct node{
	PII s;
	int x;
	friend bool operator<(node x,node y){
		if(x.s.fi==y.s.fi)
			return x.s.se>y.s.se;
		return x.s.fi>y.s.fi;
	}
};priority_queue<node>q;
void add(int s2,int s3,int x){
	q.push({{s2,s3},x});
}
void merge(int opt,int x,int y,int z,PII s){
	int a[5];
	a[1]=x,a[2]=y,a[3]=z,sort(a+1,a+3+1),x=a[1],y=a[2],z=a[3];
	ans.push_back({opt,x,y,z});
	if(opt==2)
		add(s.fi+1,s.se,x);
	else
		add(s.fi,s.se+1,x);
}
void solve(){
	cin>>n,sum=c2=c3=0;
	for(int i=1;i<=n;i++)
		cin>>a[i],sum+=a[i];
	while(sum%2==0)sum/=2,c2++;
	while(sum%3==0)sum/=3,c3++;
	l=sum;
	for(int i=1;i<=n;i++)
		if(a[i]%l!=0)
			return cout<<"No\n",void();
	ans.clear();
	while(q.size())q.pop();
	for(int i=1,s2,s3;i<=n;i++){
		s2=s3=0;
		while(a[i]%2==0)a[i]/=2,s2++;
		while(a[i]%3==0)a[i]/=3,s3++;
		if(s2>c2||s3>c3||a[i]!=l)
			return cout<<"No\n",void();
		add(s2,s3,i);
	}
	while(q.size()){
		PII x=q.top().s;
		if(x==PII{c2,c3})
			break;
		int s=0;
		while(q.size()&&q.top().s==x)
			f[++s]=q.top().x,q.pop();
		if(s==1)
			return cout<<"No\n",void();
		if(s&1)
			if(x.se<c3)
				merge(3,f[s],f[s-1],f[s-2],x),s-=3;
			else
				return cout<<"No\n",void();
		if(x.fi<c2)
			while(s)
				merge(2,f[s],f[s-1],1e9,x),s-=2;
		else if(s%3!=0)
			return cout<<"No\n",void();
		else
			while(s)
				merge(3,f[s],f[s-1],f[s-2],x),s-=3;
	}
	cout<<"Yes\n";
	cout<<ans.size()<<"\n";
	for(auto x:ans)
		x.print();
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	int T;
	cin>>T;
	while(T--)solve();
	return 0;
}