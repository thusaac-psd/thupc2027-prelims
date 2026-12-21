#include<bits/stdc++.h>
using namespace std;
int n,m,l,r,f=1;
string s; 
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>n;
    if(n%2==0){
	    m=(n+1)/2;
	    l=1,r=n;
		cout<<m<<endl;
		for(int i=1;i<=m;i++){
			cout<<i<<' '<<i+m-1<<endl;
		}
	    cin>>s;
	    for(int i=0;i<s.size();i++){
	    	if(l==r) break;
	    	if(f&&s[i]=='0') l=max(l,i+1+m);
	    	if(s[i]=='1'){
	    		f=0;
	    		l=max(l,i+1);
	    		r=min(r,i+m);
			}
		}
		cout<<l;	
	}
	else{
		m=(n+1)/2;
	    l=1,r=n;
		cout<<m<<endl;
		for(int i=1;i<=m;i++){
			cout<<i<<' '<<i+m-2<<endl;
		}
	    cin>>s;
	    for(int i=0;i<s.size();i++){
	    	if(l==r) break;
	    	if(f&&s[i]=='0') l=max(l,i+m);
	    	if(s[i]=='1'){
	    		f=0;
	    		l=max(l,i+1);
	    		r=min(r,i+m-1);
			}
		}
		cout<<l;
	}
    
    
	return 0;
}
//https://www.luogu.com.cn/article/lgjufdhj