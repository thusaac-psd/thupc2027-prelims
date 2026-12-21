#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5;
const int inf = 1e9;
char s[N];
int sum[N];
int main(){
	int n;
	cin>>n;
	int m;
	if(n%2==0) m=n/2;
	else m=n/2+1;
	cout<<m<<endl;
		for(int i=1;i<=m;i++){
			int l=i;
			int r=i+m-1;
			cout<<l<<" "<<r<<endl;
		}
		cin>>s+1;
		for(int i=1;i<=m;i++){
			int l=i;
			int r=i+m-1;
			if(s[i]=='0'){
				sum[l]+=-inf;
				sum[r+1]-=-inf;
			}
			else{
				sum[l]+=1;
				sum[r+1]-=1;
			}
		}
		int id=1;
		for(int i=1;i<=n;i++){
			sum[i]=sum[i-1]+sum[i];
			if(sum[i]>sum[id]) id=i;
		}
		cout<<id<<endl;
}