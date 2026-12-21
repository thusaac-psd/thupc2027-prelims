#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
#define ll long long
#define pii pair<int,int>
#define pb push_back


template<typename T> void chkmin(T& x,T y) {if(y<x) x=y;}
template<typename T> void chkmax(T& x,T y) {if(x<y) x=y;}


int n;
int p[N];
string s;

vector<int>op;

void solve(){
	
	cin>>n>>s;
	s=' '+s;
	
	for(int i=0;i<=n+5;i++) p[i]=0;
	op.clear(); 
	
	for(int i=1;i<=n;i++){
		if(s[i]-'0'==p[i]) continue;
		if(s[i]=='1'){
			if(i+1>n){
				cout<<-1<<'\n';
				return;
			}
			op.pb(i+1);
			int v=p[i+1]^1;
			p[i]=p[i+1]=p[i+2]=v;
			
			
			
			if(p[i]==s[i]-'0'&&p[i+1]==s[i+1]-'0'&&p[i+2]==s[i+2]-'0') continue; 
			
			if(i+2>n){
				cout<<-1<<'\n';
				return;
			} 
			 
			op.pb(i+2);
			
			v=p[i+2]^1;
			p[i+1]=p[i+2]=p[i+3]=v;
		}
		
//		for(int j=1;j<=n;j++) cout<<p[j];
//		cout<<'\n';
		
	}
	
	if(op.size()>n-1){
		cout<<-1<<'\n';
		return;
	}
	
	cout<<op.size()<<'\n';
	for(int x:op) cout<<x<<' ';
	cout<<'\n'; 
	
}

//int a[N];
//
//bool check(){
//	
//	for(int i=1;i<=n;i++) a[i]=0;
//	
//	if(op.size()>n-1){
//		return 1;
//	}
//	
//	for(int x:op){
//		
//		for(int p=x-1;p>=1;p--){
//			if(a[p]==a[x]){
//				a[p]^=1;
//				break;
//			}
//			
//		}
//		
//		for(int p=x+1;p<=n;p++){
//			if(a[p]==a[x]){
//				a[p]^=1;
//				break;	
//			}
//		}
//		
//		a[x]^=1;
//		
//	} 
//	
//	for(int i=1;i<=n;i++){
////		cout<<a[i]<<' '; 
//		if(s[i]-'0'!=a[i]) return 0; 
//	}
//	
////	cout<<'\n';
//	
//	return 1;
//	
//} 


int main(){
	ios::sync_with_stdio(false);
	cin.tie(0),cout.tie(0);
	
	int t;
	cin>>t;
//	t=1; 
	while(t--){
		solve();
//		if(check()) cout<<"Yes\n";
//		else cout<<"No\n";
//		cout<<check()<<'\n';
	}
	
	
	return 0;
}
