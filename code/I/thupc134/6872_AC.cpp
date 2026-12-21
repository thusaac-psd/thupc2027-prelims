#include<bits/stdc++.h>
#define int __int128
using namespace std;
int t,a[7],b[7],A[10],B[10];
const int N=2000000009;
int rd(){
	int x=0,w=1;char c=getchar();
	while(c<'0'||c>'9'){
		if (c=='-') w=-1;
		c=getchar();
	}
	while(c>='0'&&c<='9'){
		x=x*10+c-'0';
		c=getchar();
	}
	return x*w;
}
void work(int k){
	int xxx=0,yyy=0;
	for(int i=1;i<=3;i++)
		if (i!=k)
			xxx+=b[2*i-1],yyy+=b[2*i];
	b[2*k-1]=xxx-b[2*k-1];b[2*k]=yyy-b[2*k];
	return ;
}
multiset<int> aaa,bbb;
multiset<int>::iterator it1,it2;
void solve(){
	for(int i=1;i<=6;i++) a[i]=rd();
	for(int i=1;i<=6;i++) b[i]=rd();
	A[1]=(a[1]-a[3])*N+(a[2]-a[4]);
	A[2]=(a[3]-a[5])*N+(a[4]-a[6]);
	A[3]=(a[5]-a[1])*N+(a[6]-a[2]);
	B[1]=(b[1]-b[3])*N+(b[2]-b[4]);
	B[2]=(b[3]-b[5])*N+(b[4]-b[6]);
	B[3]=(b[5]-b[1])*N+(b[6]-b[2]);
	for(int i=1;i<=3;i++){
		aaa.insert(A[i]);
		bbb.insert(B[i]);
	}
	for(it1=aaa.begin(),it2=bbb.begin();it1!=aaa.end();it1++,it2++)
		if ((*it1)!=(*it2)){
			cout<<"No\n";
			return ;
		}
	if (A[1]!=B[1]){
		if (B[2]==A[1]) work(2),swap(B[1],B[2]);
		else work(1),swap(B[1],B[3]);
	}
	if (A[2]!=B[2]) work(3),swap(B[2],B[3]);
	pair<int,int> T1,T2,T3;
	T1=make_pair(a[3]+a[5]-2*a[1],a[1]+a[5]-2*a[3]);
	T2=make_pair(a[4]+a[6]-2*a[2],a[2]+a[6]-2*a[4]);
	T3=make_pair(b[1]-a[1],b[2]-a[2]);
	// cout<<T1.first<<' '<<T1.second<<' '<<T2.first<<' '<<T2.second<<' '<<T3.first<<' '<<T3.second<<endl;
	int y=0;
	if ((T2.first*T3.first-T1.first*T3.second)%(T1.second*T2.first-T2.second*T1.first)==0)
		y=(T2.first*T3.first-T1.first*T3.second)/(T1.second*T2.first-T2.second*T1.first);
	else{
		cout<<"No\n";
		return ;
	}
	// cout<<y<<endl;
	if (T1.first!=0)
		if ((T3.first-T1.second*y)%T1.first==0){
			cout<<"Yes\n";
			return ;
		}
		else{
			cout<<"No\n";
			return ;
		}
	if (T2.first!=0)
		if ((T3.second-T2.second*y)%T2.first==0){
			cout<<"Yes\n";
			return ;
		}
		else{
			cout<<"No\n";
			return ;
		}
	if (T3.first%y==0&&T3.second%y==0){
		cout<<"Yes\n";
		return ;
	}
	else{
		cout<<"No\n";
		return ;
	}
	return ;
}
signed main(){
	ios::sync_with_stdio(false);
	t=rd();
	while(t--){
		solve();
		aaa.clear();bbb.clear();
	}
	return 0;
}