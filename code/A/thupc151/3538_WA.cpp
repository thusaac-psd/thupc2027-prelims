#include <iostream>
#include <string>
#include <cstring>
using namespace std;
void solve(){
	string a,b;
	cin>>a>>b;
	if(a.length()%2!=b.length()%2){
		cout<<"0";
		return ;
	}
	int A[27]={0},B[27]={0};
	for(char c:a){
		A[c-'a']=(A[c-'a']+1)%2;
	}
	for(char c:b){
		B[c-'a']=(B[c-'a']+1)%2;
	}
	for(int i=0;i<26;i++){
		if(A[i]!=B[i]){
			cout<<"0";
			return ;
		}
	}
	if(a.length()==2&&b.length()==2){
		if(a!=b){
			cout<<"0";
			return ;
		}
	}
	cout<<1;
}
int main() {
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
    int t;
    cin>>t;
    while(t--){
    	solve();
	} 
	cout<<endl;
    return 0;
}