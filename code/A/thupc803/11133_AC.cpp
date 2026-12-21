#include<bits/stdc++.h>
using namespace std;
const int N=1e6+10;
int a[36];
int b[36];
int c[N];
int t;
int main(){
	cin>>t;
	while(t--){
		memset(a,0,sizeof(a));
		memset(b,0,sizeof(b));
		string s,s1;
		cin>>s>>s1;
		for(int i=0;i<s.size();i++){
			a[s[i]-'a']++;
		}
		for(int i=0;i<s1.size();i++) {
			b[s1[i]-'a']++; 
		}
		bool f=1;
		for(int i=0;i<26;i++){
			//cout<<char(i+'a')<<"    "<<a[i]<<"   "<<b[i]<<"   "<<abs(a[i]-b[i])%2<<endl;
			if(abs(a[i]-b[i])%2==1) {
				f=0;
				break;
			}
		}
		if(f) cout<<"1";
		else cout<<"0";
	}
	
	return 0;
}