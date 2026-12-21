#include<bits/stdc++.h>
using namespace std;
long long n,m,x,cnt,ans,a[1000005],b[1000005],v[1000005];
char c; 
int main(){
	cin>>n,v[0]=-1;
	if(n==2){
		cout<<"1"<<endl<<"1 1"<<endl;
		cin>>x,cout<<(x?1:2)<<endl;
		return 0;
	}
	x=2,cnt=1,a[1]=1,b[1]=2;
	while(x+2<n)cnt++,a[cnt]=x,b[cnt]=x+2,x+=2;
	cnt++,a[cnt]=x,b[cnt]=n-1,cout<<cnt<<endl;
	for(int i=1;i<=cnt;i++)cout<<a[i]<<" "<<b[i]<<endl;
	for(int i=1;i<=cnt;i++){
		cin>>c;
		if(c=='1')
			for(int j=a[i];j<=b[i];j++)
			    v[j]++;
		else
			for(int j=a[i];j<=b[i];j++)
			    v[j]--;
	}
	for(int i=1;i<=n;i++)
	    if(v[ans]<v[i])
	        ans=i;
	cout<<ans<<endl;
    return 0;
}