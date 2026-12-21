#include<bits/stdc++.h>
using namespace std;
long long n,m;
char c[1000005]; 
int main(){
	cin>>n;
	cout<<n-1<<endl;
	for(int i=1;i<n;i++)cout<<i<<" "<<i<<endl;
	for(int i=1;i<n;i++)cin>>c[i];
	for(int i=1;i<n;i++)
	    if(c[i]=='1'){
	    	cout<<i<<endl;
	    	return 0;
		}
	cout<<n<<endl;
    return 0;
}