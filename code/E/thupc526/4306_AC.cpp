#include <bits/stdc++.h>
using namespace std;
int n,id[400005][2],xy[400005][2],ct,rt[400005],as;
string s;
int gtmd(int l,int r){
	for (int i=20;i>=0;i--){
		if ((1<<i)<(r-l+1)){
			return l+(1<<i)-1;
		}
	}
	return l;
}
void bd(int d,int l,int r,int ll,int rr){
	int mid=gtmd(l,r);
	int midd=gtmd(ll,rr);
	if (d==1){
		ct++;
		xy[ct][0]=l;
		xy[ct][1]=mid;
		id[d][0]=ct;
		id[d][1]=0;
		bd(d*2,l,mid,mid+1,r);
		bd(d*2+1,mid+1,r,-1,-1);
	}
	else if (l==r){
		return;
	}
	else{
		if (ll>0){
			ct++;
			xy[ct][0]=mid+1;
			xy[ct][1]=midd;
			id[d][0]=ct;
			id[d+1][0]=ct;
			id[d][1]=1;
			id[d+1][1]=0;
		}
		bd(d*2,l,mid,mid+1,r);
		bd(d*2+1,mid+1,r,-1,-1);
	}
}
void dfs(int d,int l,int r){
	if (l==r){
		as=l;
		return;
	}
	int mid=gtmd(l,r);
	if (rt[id[d][0]]==0){
		if (id[d][1]==1){
			dfs(d*2,l,mid);
		}
		else dfs(d*2+1,mid+1,r);
	}
	else{
		if (id[d][1]==0){
			dfs(d*2,l,mid);
		}
		else dfs(d*2+1,mid+1,r);
	}
}
int main(){
	cin>>n;
	bd(1,1,n,0,0);
	cout<<ct<<endl;
	fflush(stdout);
	for (int i=1;i<=ct;i++){
		printf("%d %d\n",xy[i][0],xy[i][1]);
		fflush(stdout);
	}
	cin>>s;
	for (int i=1;i<=s.size();i++) rt[i]=s[i-1]-'0';
	dfs(1,1,n);
	cout<<as;
	fflush(stdout);
	return 0; 
} 