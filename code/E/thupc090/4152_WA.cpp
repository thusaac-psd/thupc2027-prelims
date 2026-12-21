#include<bits/stdc++.h>
using namespace std;
int n;
string s;
struct node{
	int l,r;
}; 
vector<node>v;
void solve(int l,int r){
	if(l==r){
		return;
	}
	int mid=(l+r)/2;
	v.push_back({l,mid});
	solve(l,mid);
	solve(mid+1,r); 
}
int main(){
	cin>>n;
	solve(1,n);
	cout<<v.size()<<endl;
	for(int i=0;i<v.size();i++){
		cout<<v[i].l<<" "<<v[i].r<<endl;
	}
	cin>>s;
	int l=1,r=n;
	for(int i=0;i<v.size();i++){
		if(l<=v[i].l&&v[i].r<=r){
			int mid=(l+r)/2;
			if(s[i]=='1'){
				if(v[i].r==mid){
					r=mid;
				}
				else{
					l=mid+1;
				}
			}
			else{
				if(v[i].r==mid){
					l=mid+1;
				}
				else{
					r=mid;
				}
			}
		}
	}
	cout<<l<<endl;
	return 0;
}
