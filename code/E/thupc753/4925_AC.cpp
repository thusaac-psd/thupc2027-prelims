#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int N=1e5+10;
int n;
int m;
int a[N],b[N];
int main() {
	cin>>n;
	if(n==2) {
		cout<<1<<'\n';
		cout<<1<<' '<<1<<'\n';
		cout.flush();
		string res;
		cin>>res;
		if(res[0]=='1') {
			cout<<1<<'\n';
		} else {
			cout<<2<<'\n';
		}
		cout.flush();
		return 0;
	}
	int cnt=(n+1)>>1;
	cout<<cnt<<'\n';
	cout<<1<<' '<<2<<'\n';
	cout.flush();
	for(int i=2; i<cnt; i++) {
		cout<<((i-1)<<1)<<' '<<(i<<1)<<'\n';
	}
	if((cnt<<1)==n) {
		cout<<((cnt-1)<<1)<<' '<<(((cnt-1)<<1)|1)<<'\n';
	} else {
		cout<<((cnt-1)<<1)<<' '<<((cnt-1)<<1)<<'\n';
	}
	cout.flush();
	string res;
	cin>>res;
	int p1=0,p2=0;
	for(int i=0; i<cnt; i++) {
		if(res[i]=='1') {
			if(p1==0) {
				p1=i+1;
			} else {
				p2=i+1;
			}
		}
	}
	if(p1==0) {
		cout<<n<<'\n';
	} else if(p2==0) {
		cout<<(p1<<1)-1<<'\n';
	} else {
		cout<<(p1<<1)<<'\n';
	}
	cout.flush();
	return 0;
}