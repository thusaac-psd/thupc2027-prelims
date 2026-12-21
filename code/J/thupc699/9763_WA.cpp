#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int a[N];
vector<int> ans;
int cnt=0; 
int g(int s,int l,int o){
	int k=0;
	for(int i=0;i<l%3;i++){
		//cnt++;
		ans.push_back(s+1*o+i*o);
		ans.push_back(s+2*o+i*o);
		k=s+2*o+i*o;
		cnt+=2;
	}
	for(int i=0;i<l/3;i++){
		ans.push_back(s+(l%3+i*3+1)*o);
		k=s+(l%3+i*3+1)*o;
		cnt++; 
	}
	return k;
}
int n;
bool check(int o){
	int p=1;
	int cn=0;
	for(int i=((o==1) ? 1 : n);((o==1) ? (i<=n+1) : (i>=0));i+=((o==1) ? (1) : (-1))){
		//cout << i << ' ';
		if(a[i-1*o]==1 && a[i]==0){
			if(g(i-cn*o,cn,o)>n || g(i-cn*o,cn,o)<1) p=0;
			cn=0;
		}
		if(a[i]==1){
			cn++;
		}	
	}
	//cout << endl;
	return p;
}
void cou(){
	cout << cnt << "\n";
	for(int i=0;i<cnt;i++){
		cout << ans[i] << ' ';
	}
	cout << "\n";
} 
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); 
	int T;
	cin >> T;
	while(T--){
		//int n;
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
		ans.clear(); 
		cnt=0; 
		a[n+1]=a[0]=0;
		if(check(1)){
			cou(); 
			continue;
		}
		ans.clear(); 
		cnt=0;
		if(check(-1)){
			cou(); 
			continue;
		}
		for(int i=1;i<=n;i++){
			a[i]=a[i]^1;
		}
		ans.clear(); 
		cnt=0; 
		if(n==2){
			ans.push_back(1);
			cnt++;
		}
		else{
			g(1,n,1);
		}
		if(check(1)){
			//cout << ":"; 
			cou(); 
			continue;
		}
		ans.clear(); 
		cnt=0;
		if(n==2){
			ans.push_back(1);
			cnt++;
		}
		else{
			g(1,n,1);
		}
		if(check(-1)){
			cou(); 
			continue;
		}
		cout << -1 << "\n";
	} 
	return 0;
}