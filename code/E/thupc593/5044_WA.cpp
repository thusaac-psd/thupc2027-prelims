#include<iostream>
#include<cstdio>
#include<cmath>
using namespace std;
int n,ak1[1000],ak2[1000],m=1;
bool ans[100005];
void build(int l,int r,int d){
//	cout<<l<<" "<<r<<" "<<d<<"\n";
	if(d>ceil(log2(r-l+1))+1)return;
	int mid=(l+r)/2;
//	l mid , mid+1 r
	int lmid=(l+mid)/2,rmid=(mid+1+r)/2;
//	l lmid , lmid+1 mid , mid+1 rmid , rmid+1 r
	m++,ak1[m]=lmid+1,ak2[m]=rmid;
	build(l,mid,d+1);build(mid+1,r,d+1);
	return;
}
int main(){
	cin>>n;
	ak1[1]=1,ak2[1]=(n+1)/2;
	build(1,n,1);cout<<m<<endl;
	for(int i=1;i<=m;i++)cout<<ak1[i]<<" "<<ak2[i]<<endl;
	for(int i=1;i<=m;i++){
		char c;cin>>c;
		if(c=='0')for(int j=ak1[i];j<=ak2[i];j++)ans[j]=1;
		else{
			for(int j=1;j<ak1[i];j++)ans[j]=1;
			for(int j=ak2[i]+1;j<=n;j++)ans[j]=1;
		}
//		for(int j=1;j<=n;j++)cout<<ans[j]<<" ";cout<<"\n";
	}
	for(int i=1;i<=n;i++)if(!ans[i]){cout<<i<<endl;break;}
	return 0;
}