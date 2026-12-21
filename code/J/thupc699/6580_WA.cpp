#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int a[N];
vector<int> ans;
int cnt=0; 
int g(int s,int l,int o){
	int k=0;
	for(int i=1;i<=l%3;i++){
		//cnt++;
		ans.push_back(s+1*o);
		ans.push_back(s+2*o);
		k=s+2;
		cnt+=2;
	}
	for(int i=0;i<l/3;i++){
		ans.push_back(s+(l%3+i*3+1)*o);
		k=s+l%3+i*3+1;
		cnt++; 
	}
	return k;
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); 
	int T;
	cin >> T;
	while(T--){
		int n;
		cin >> n;
		for(int i=1;i<=n;i++){
			char x;
			cin >> x;
			a[i]=int(x-'0');
		} 
		if(n==1){
			if(a[1]==0){
				cout << 0 << "\n";
				cout << "\n";
			}
			else{
				cout << 1 << "\n";
				cout << 1 << "\n";
			}
			continue;
		}
		int p=0;
		ans.clear(); 
		cnt=0; 
		a[n+1]=a[0]=0;
		int cn=0;
		for(int i=1;i<=n+1;i++){
			if(a[i-1]==1 && a[i]==0){
				if(g(i-cn,cn,1)>n) p=1;
				cn=0;
			}
			if(a[i]==1){
				cn++;
			}
		}
		if(p==0){
			cout << cnt << "\n";
			for(int i=0;i<cnt;i++){
				cout << ans[i] << ' ';
			}
			cout << "\n";
			continue;
		}
		p=0;
		ans.clear(); 
		cnt=0;
		cn=0;
		for(int i=n;i>=0;i--){
			if(a[i+1]==1 && a[i]==0){
				if(g(i+cn,cn,-1)>n) p=1;
				cn=0;
			}
			if(a[i]==1){
				cn++;
			}
		}
		if(p==0){
			cout << cn << "\n";
			for(int i=0;i<cn;i++){
				cout << ans[i] << ' ';
			}
			cout << "\n";
			continue;
		}
		cout << -1 << "\n";
	} 
	return 0;
}