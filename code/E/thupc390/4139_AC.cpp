#include<bits/stdc++.h>
using namespace std;
int n,m;string s;
int main(){
	cin>>n;m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
		cout<<i<<' '<<i+m-1<<'\n';
	} 
	cout.flush();
	cin>>s;
	if(s[0]=='0'&&s[m-1]=='0')cout<<n<<endl;
	else if(s[0]=='1'&&s[m-1]=='1')cout<<m<<endl;
	else{
		if(s[0]=='1'){
			int count=0;
			for(int i=0;i<m;i++){
				if(s[i]=='1')count++;
				else{
					break;
				}
			}
			cout<<count<<endl;
		}else{
			int count=0;
			for(int i=0;i<m;i++){
				if(s[i]=='0')count++;
				else{
					break;
				}
			}
			cout<<m+count<<endl;
		} 
		
	}
} 