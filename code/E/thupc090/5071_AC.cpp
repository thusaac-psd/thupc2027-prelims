#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
int n,sum1[N],sum2[N];
string s;
struct node{
	int l,r;
}; 
vector<node>v;
int main(){
	cin>>n;
	if(n==2){
		cout<<1<<endl<<1<<" "<<1<<endl;
		cin>>s;
		if(s=="1"){
			cout<<1<<endl;
		}
		else{
			cout<<2<<endl;
		}
		return 0;
	} 
	v.push_back({1,2});
	for(int i=2;i+2<n;i+=2){
		v.push_back({i,i+2});
	}
	if(n>2){
		if(n%2){
			v.push_back({n-1,n});
		}
		else{
			v.push_back({n-2,n-1});
		}
	}
	cout<<v.size()<<endl;
	for(int i=0;i<v.size();i++){
		cout<<v[i].l<<" "<<v[i].r<<endl;
	}
	cin>>s;
	int cnt=0;
	for(int i=0;i<v.size();i++){
		for(int j=v[i].l;j<=v[i].r;j++){
			sum1[j]++;
		}
		if(s[i]=='1'){
			cnt++;
			for(int j=v[i].l;j<=v[i].r;j++){
				sum2[j]++;
			}
		}
	}
	for(int i=1;i<=n;i++){
		if(sum1[i]==sum2[i]&&sum1[i]==cnt){
			cout<<i<<endl;
		}
	}
	return 0;
}
