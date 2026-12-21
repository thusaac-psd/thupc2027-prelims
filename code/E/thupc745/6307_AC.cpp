#include <bits/stdc++.h>
using namespace std;
long long n,m,a=-1,len,b;
string s;
int main() {
fflush(stdout);
cout.flush();
cin>>n;
m=(n+1)/2;
	cout<<m<<endl;
	for(int i=1;i<=m;i++){
	cout<<i<<" "<<m+i-1<<endl;
	}
	cin>>s;
	len=s.size();
	for(int i=0;i<len;i++){
	if(s[i]=='1'){
	    if(a==-1){
			a=i+1;
		}
		b++;
	}
	}
	if(a==-1){
    cout<<n;
	}	
	else if(a==1){
	cout<<b;
	}
	else{
	cout<<m+a-1;
	}
	return 0;
}