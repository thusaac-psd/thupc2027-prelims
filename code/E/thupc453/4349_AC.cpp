#include<bits/stdc++.h>
using namespace std;
int n;
int m;
struct Node{
	int l,r;
} ans[114514];
int cnt;
string s;
int x;
int op;
 
int main(){
	
	cin>>n;
	
	if(n==1){
		cout<<1<<'\n';
		cout<<1<<'\n';
		cout.flush();
		cin>>s;
		cout<<1;
		cout.flush();
		return 0;
	}
	
	op=n;
	n--;
	
	if(n==1){
		cout<<1<<'\n';
		cout<<1<<' '<<1<<'\n';
		cout.flush();
		cin>>s;
		if(s[0]=='1')
		  cout<<1;
		else
		  cout<<2; 
		
		cout.flush();	 
		
		return 0;  
	}
	
	ans[++cnt]={1,2};
	
	for(int i=2;i+2<=n;i+=2){
		ans[++cnt]={i,i+2};
	}
	
	if(ans[cnt].r==n)
	  ans[++cnt]={n,n};
	else{
		x=ans[cnt].r;
		ans[++cnt]={x,n};
	}  
	
	cout<<cnt<<'\n';
	for(int i=1;i<=cnt;i++)
	  cout<<ans[i].l<<' '<<ans[i].r<<'\n';
	cout.flush();
	
	cin>>s;
	
	for(int i=0;i<cnt;i++){
		if(s[i]=='1'){
			if(i==0){
				if(s[1]=='0')
				  op=1;
				else
				  op=2;  
			}
			else if(i==cnt-1){
				op=ans[cnt].r;
			}
			else{
				if(s[i+1]=='0'){
					op=ans[i+1].l+1;
				}
				else{
					op=ans[i+1].r;
				}		
			}
			
			break;
		}
		
	}  
	
	cout<<op;
	cout.flush();
	
	return 0;
}