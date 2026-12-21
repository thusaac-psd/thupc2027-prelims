#include<bits/stdc++.h>
using namespace std;
typedef pair<int,int> p;
int n,m;
map<p,int> mp,mp2;
char s[100005];
struct node{
	int l,r,mid;
};
vector<node> v[100005],ans;
void work(int k,int l,int r){
	if(l==r) return;
	m=max(m,k);
	int mid=l+r>>1;
	v[k].push_back({l,r,mid});
	work(k+1,l,mid);
	work(k+1,mid+1,r);
}
void work2(int l,int r){
	if(l==r){
		cout<<l<<endl;
		return;
	}
	int id=mp[{l,r}];
	int mid=l+r>>1;
	if(s[id]=='1'){
		if(mp2[{l,r}]) work2(mid+1,r);
		else work2(l,mid);
	}
	else{
		if(mp2[{l,r}]) work2(l,mid);
		else work2(mid+1,r);
	}
}
int main(){
	cin>>n;
	work(1,1,n);
	for(int i=1;i<=m;i++){
		for(int j=0;j<v[i].size();j++){
			if(j<v[i].size()&&v[i][j+1].l==v[i][j].r+1){
				mp[{v[i][j].l,v[i][j].r}]=mp[{v[i][j+1].l,v[i][j+1].r}]=ans.size();
				mp2[{v[i][j].l,v[i][j].r}]=1,mp2[{v[i][j+1].l,v[i][j+1].r}]=0;
				ans.push_back({v[i][j].mid+1,v[i][j+1].mid,0});
				j++;
			}
			else{
				mp[{v[i][j].l,v[i][j].r}]=ans.size();
				mp2[{v[i][j].l,v[i][j].r}]=1;
				ans.push_back({v[i][j].mid+1,v[i][j].r,0});
			}
		}
	}
	cout<<ans.size()<<endl;
	for(node x:ans){
		printf("%d %d\n",x.l,x.r);
	}
	fflush(stdout);
	scanf("%s",s);
	work2(1,n);
	return 0;
}