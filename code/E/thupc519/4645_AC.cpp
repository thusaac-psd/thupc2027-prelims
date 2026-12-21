#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin>>n;
	if(n%2==0){
		cout<<n/2<<endl;
		for(int i=1;i<=n/2;i++){
			cout<<i<<" "<<i+n/2-1<<endl;
			fflush(stdout);
		}
		string s;
		cin>>s;s=" "+s;
		int flag=0;
		for(int i=1;i<=n/2;i++)
			flag|=s[i]-'0';
		if(!flag){
			cout<<n<<endl;
		}else{
			if(s[1]=='1'&&s[n/2]=='1')
				cout<<n/2<<endl;
			else if(s[1]=='1'){
				for(int i=2;i<=n/2;i++){
					if(s[i]=='0'){
						cout<<i-1<<endl;
						break;
					}
				}
			}else{
				for(int i=n/2-1;i>=1;i--){
					if(s[i]=='0'){
						cout<<n/2+i<<endl;
						break;
					}
				}				
			}
		}
		fflush(stdout);
	}else{
		cout<<n/2+1<<endl;
		for(int i=1;i<=n/2+1;i++){
			cout<<i<<" "<<i+n/2<<endl;
			fflush(stdout);
		}
		string s;
		cin>>s;s=" "+s;
		if(s[1]=='1'&&s[n/2+1]=='1')
			cout<<n/2+1<<endl;
		else if(s[1]=='1'){
			for(int i=2;i<=n/2+1;i++){
				if(s[i]=='0'){
					cout<<i-1<<endl;
					break;
				}
			}
		}else{
			for(int i=n/2;i>=1;i--){
				if(s[i]=='0'){
					cout<<n/2+1+i<<endl;
					break;
				}
			}					
		}
		fflush(stdout);		
	}
	return 0;
}