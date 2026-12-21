#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin>>n;
	if(n==1){
		cout<<1;
		cout.flush();
		string s;
		cin>>s;
		cout<<1<<" "<<1<<endl;
		cout.flush();
	} 
	if(n==2){
		cout<<1;
		cout.flush();
		cout<<1<<" "<<1<<endl;
		cout.flush();
		string s;
		cin>>s;
		if(s[0]=='0'){
			cout<<2;
			cout.flush();
		}
		else{
			cout<<1;
			cout.flush();
		}
	}
	if(n==3){
		cout<<2;
		cout.flush();
		cout<<1<<" "<<2<<endl;
		cout.flush();
		cout<<2<<" "<<2<<endl;
		cout.flush();
		string s;
		cin>>s;
		if(s[0]=='0'){
			cout<<3;
			cout.flush();
		}
		else{
			if(s[1]=='0'){
				cout<<1;
				cout.flush();
			}
			else{
				cout<<2;
				cout.flush();
			}
		}
	}
	if(n>3){
		int i;
		if((n-1)%2==1)
		cout<<n/2+1<<endl;
		else
		cout<<(n-1)/2+1<<endl;
		cout.flush();
		cout<<2<<" "<<n-1<<endl;
		cout.flush();
		for(i=1;2*i+1<n;i++){
			cout<<2*i-1<<" "<<2*i+1<<endl;
			cout.flush();
		}
		cout<<2*(i-1)<<endl;
		cout.flush(); 
		string s;
		cin>>s;
		if(s[0]==s[1]&&s[0]=='0'){
			cout<<n;
			cout.flush();
		}
		else if(s[0]=='0'&&s[1]=='1'){
			cout<<1;
			cout.flush();
		}
		else{
			int f=0;
			for(i=1;i<s.size()-2;i++){
				if(s[i]=='1'&&s[i+1]=='0'){
					cout<<i*2;
					cout.flush();
					f=1;
				}
				if(s[i]=='1'&&s[i+1]=='1'){
					cout<<2*i-1;
					cout.flush();
					f=1;
				}
			}
			if(f==0){
				if(s[s.size()-2]=='1'&&s[s.size()-3]=='1'){
					if((n-1)%2==1){
						cout<<(n-1)/2*2-1;
					}
					else{
						cout<<((n-1)/2-1)*2-1; 
					}
					cout.flush();
				}
				else if(s[s.size()-1]=='1'&&s[s.size()-2]=='1'){
					if((n-1)%2==1){
						cout<<(n-1)/2*2;
					}
					else{
						cout<<((n-1)/2-1)*2; 
					}
					cout.flush();					
				}
				else if(s[s.size()-1]=='0'&&s[s.size()-2]=='1'){
					if((n-1)%2==1){
						cout<<(n-1)/2*2+1;
					}
					else{
						cout<<((n-1)/2-1)*2+1; 
					}
					cout.flush();
				}
				else{
					if((n-1)%2==1){
						cout<<(n-1)/2*2+2;
					}
					else{
						cout<<((n-1)/2-1)*2+2; 
					}
					cout.flush();					
				}
			}
		}
	}
	return 0;
} 