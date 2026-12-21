#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
char a[N];
int n;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>n;
	int len=n/2;
	int m=n-len;
	cout<<m<<endl; 
	for(int i=1;i<=m;i++){
		cout<<i<<" "<<i+len-1<<endl;
	}
	for(int i=1;i<=m;i++)cin>>a[i];
	int num=0;
	for(int i=1;i<=m;i++){
		if(a[i]=='1')num++;
	}
	if(a[1]=='1'){
		cout<<num<<endl;
	}
	else{
		cout<<n-num<<endl;
	}
	return 0;
}