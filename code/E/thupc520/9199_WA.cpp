#include<bits/stdc++.h>
using namespace std;
int n;
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	cout.flush();
	for(int i=1;i<=(n+1)/2;i++){
		cout<<i<<" "<<(n+1)/2+i-1<<endl;
		cout.flush();
	}
	string s;
	cin>>s;
	int m=(n+1)/2;
	if(s[0]==0&&s[m-1]==0){
		cout<<n<<endl;
		cout.flush();
		return 0;
	}
	int first;
	for(int i=0;i<m;i++){
		if(s[i]=='1'){
			first=i;
			break;
		}
	}
	int last;
	for(int i=m-1;i>=0;i--){
		if(s[i]=='1'){
			last=i;
			break;
		}
	}
	if(first==0){
		cout<<last+1<<endl;
		cout.flush();
	}
	else{
		cout<<n/2+first+1<<endl;
		cout.flush();
	}
	return 0;
} 