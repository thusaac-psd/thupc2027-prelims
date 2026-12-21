#include<bits/stdc++.h>
using namespace std;
char s[200005];
int main() {
    int n,m=n/2;
    cin>>n;
    m=n/2;	
    cout<<n-m<<"\n";
    for(int i=1;i<=n-m;i++)cout<<i<<" "<<i+m-1<<endl;
	for(int i=1;i<=n-m;i++)cin>>s[i];
	if(s[1]=='1'){
		int x = 2;
		while(s[x]=='1') x++;
		cout<<n/2+x-(n/2+1)<<"\n"; 
	}//4-5
	else{
		int x =2;
		while(s[x]=='0'&&x<=n-m) x++;
		cout<<n/2+x-1<<"\n";
	}
	//1-4 2-5 3-6 4-7
	//1 0 0 0
	//1 1 0 0
	//1 1 1 0
	//1 1 1 1
	//0 1 1 1
	//0 0 1 1
	//0 0 0 1
	//0 0 0 0
	return 0;
}
