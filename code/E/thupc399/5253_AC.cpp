#include<bits/stdc++.h>
using namespace std;
int main(){
	int n;
	cin>>n;
	cout<<(n+1>>1)<<endl<<"1 "<<(n+1>>1)<<endl;
	int mid=n+1>>1;
	int l=mid,r=mid+1;
	if(n%2)cout<<"1 1"<<endl;
	for(int i=1;i<=((n+1>>1)-1-(n%2));i++,l--,r++)cout<<l<<" "<<r<<endl;
	string s;
	cin>>s;
	s="#"+s;
	if(s[1]=='1'){
		if(n%2){
			if(s[2]=='1'){
				cout<<1;
				return 0;
			}
			l=mid;
			for(int j=3;j<=mid;j++,l--){
				if(s[j]=='1'){
					cout<<l;
					return 0;
				}
			}
			cout<<l;
		}
		else{
			l=mid;
			for(int j=2;j<=mid;j++,l--){
				if(s[j]=='1'){
					cout<<l;
					return 0;
				}
			}
			cout<<l;
		}
	}
	else{
		if(n%2){
			r=mid+1;
			for(int j=3;j<=mid;j++,r++){
				if(s[j]=='1'){
					cout<<r;
					return 0;
				}
			}
			cout<<r;
		}
		else{
			r=mid+1;
			for(int i=2;i<=mid;i++,r++){
				if(s[i]=='1'){
					cout<<r;
					return 0;
				}
			}
			cout<<r;
		}
	}
	return 0;
}