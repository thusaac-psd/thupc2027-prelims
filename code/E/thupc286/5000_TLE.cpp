#include<bits/stdc++.h>
using namespace std;
int s[400005];
int main() {
	ios::sync_with_stdio(0);
    int n,m=n/2;
    cin>>n;
    m=n/2;
    for(int i=1;i<=n-m;i++)cout<<i<<" "<<i+m-1<<"\n";
	fflush(stdout);
	for(int i=1;i<=n-m;i++)cin>>s[i];
	if(s[1]==1){
		int x = 2;
		while(s[x]==1) x++;
		cout<<n/2+x-(n-m+1)<<"\n"; 
	}
	else{
		int x =2;
		while(s[x]==0&&x<=n-m) x++;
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
