#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,m;
string str;
struct node{int l,r;}q[N];
int main(){
	cin>>n;
	int m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		q[i].l=i;
		q[i].r=i+m-1;
		cout<<q[i].l<<' '<<q[i].r<<endl;
	}
	cin>>str;
	str=' '+str;
	if(str[1]=='1'){
		for(int i=1;i<=m;i++){
			if(str[i]=='0'){
				cout<<i-1<<endl;
				return 0;
			}
		}
		cout<<m<<endl;
		return 0;
	}
	else{
		for(int i=1;i<=m;i++){
			if(str[i]=='1'){
				cout<<i+m-1<<endl;
				return 0;
			}
		}
		cout<<n<<endl;
		return 0;
	}
}