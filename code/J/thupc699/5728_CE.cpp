#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int a[N];
vector<int> ans;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); 
	int T;
	cin >> T;
	while(T--){
		ans.clear(); 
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
		if((a[1]+a[2]==1) && (a[n-1]+a[n]==1)){
			cout << -1 << "\n";	
			continue;		
		}
		if((a[1]+a[2]==1)){
			int cnt=0;
			for(int i=1;i<=n-2;i++){
				if(a[i]==1){
					ans.push_back(i+1);
					ans.push_back(i+2);
					cnt+=2;
				}
			}
			if(a[n-1]+a[n]==2){
				ans.push_back(n);
				cnt++;
			}
			cout << cnt << "\n";
			for(int i=0;i<cnt;i++){
				cout << ans[i] <<  ' ';
			}
			cout << "\n"; 
		} 
		else{
			int cnt=0;
			for(int i=n;i>=3;i--){
				if(a[i]==1){
					ans.push_back(i-1);
					ans.push_back(i-2);
					cnt+=2;
				}
			}
			if(a[1]+a[2]==2){
				ans.push_back(1);
				cnt++;
			}
			cout << cnt << "\n";
			for(int i=0;i<cnt;i++){
				cout << ans[i] <<  ' ';
			}
			cout << "\n"; 
		}
	} 
	return 0;
}#include<bits/stdc++.h>
using namespace std;
const int N=2e5+10;
int a[N];
vector<int> ans;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0); 
	int T;
	cin >> T;
	while(T--){
		ans.clear(); 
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
		if((a[1]+a[2]==1) && (a[n-1]+a[n]==1)){
			cout << -1 << "\n";	
			continue;		
		}
		if((a[1]+a[2]==1)){
			int cnt=0;
			for(int i=1;i<=n-2;i++){
				if(a[i]==1){
					ans.push_back(i+1);
					ans.push_back(i+2);
					cnt+=2;
				}
			}
			if(a[n-1]+a[n]==2){
				ans.push_back(n);
				cnt++;
			}
			cout << cnt << "\n";
			for(int i=0;i<cnt;i++){
				cout << ans[i] <<  ' ';
			}
			cout << "\n"; 
		} 
		else{
			int cnt=0;
			for(int i=n;i>=3;i--){
				if(a[i]==1){
					ans.push_back(i-1);
					ans.push_back(i-2);
					cnt+=2;
				}
			}
			if(a[1]+a[2]==2){
				ans.push_back(1);
				cnt++;
			}
			cout << cnt << "\n";
			for(int i=0;i<cnt;i++){
				cout << ans[i] <<  ' ';
			}
			cout << "\n"; 
		}
	} 
	return 0;
}