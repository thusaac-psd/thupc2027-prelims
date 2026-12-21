#include<bits/stdc++.h>
using namespace std;
int n,m;
map<pair<int,int>,int> mp;
vector<pair<int,int>> v;
string s;
int ans[100005];
int getm(int l,int r){
	int mid=(l+r)>>1;
	if((mid-l+1)%2==1&&mid<r-1)mid++;
	return mid;
} 
void dfs(int l,int r){//已经知道在[l,mid]或者在[mid+1,r]了 
	//cout<<l<<" "<<r<<"\n";
	//if(mp.count({l,r}))return;
	if(l+1>=r)return;
	int mid=getm(l,r);
	int mid3=getm(l,mid); 
	int mid2=getm(mid+1,r);
	mp[{mid3+1,mid2}]=m++;
	v.push_back({mid3+1,mid2});
	dfs(l,mid);
	dfs(mid+1,r);
	return;
}
void dfs2(int l,int r,int p){//p=0:[l,mid] p=1:[mid+1,r]
	if(l==r){
		cout<<l<<endl;
		return;
	}
	if(l+1==r){
		cout<<l+p<<endl;
		return;
	}
	int mid=getm(l,r);
	int mid3=getm(l,mid); 
	int mid2=getm(mid+1,r);
	//cout<<l<<" "<<r<<" "<<p<<":"<<mid3+1<<" "<<mid2<<"\n"; 
	int tp=ans[mp[{mid3+1,mid2}]];
	if(p==0){
		if(tp)dfs2(l,mid,1);
		else dfs2(l,mid,0);
	}
	else{
		if(tp)dfs2(mid+1,r,0);
		else dfs2(mid+1,r,1);
	}
	return;
}
signed main(){
	cin>>n;
	v.push_back({1,getm(1,n)});
	m++;
	dfs(1,n);
	cout<<m<<endl;
	for(auto x:v)cout<<x.first<<" "<<x.second<<endl;
	cin>>s;
	for(int i=0;i<m;i++)ans[i]=s[i]-'0';
	dfs2(1,n,ans[0]^1);
	return 0;
}