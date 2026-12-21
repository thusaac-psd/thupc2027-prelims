#include<bits/stdc++.h>
using namespace std;
int n,l[100010],r[100010];
int main(){
	cin>>n;
	cout<<(n+1)/2<<endl;
	if(n==2){
		cout<<"1 1"<<endl;
		int x;
		cin>>x;
		if(x==0){
			cout<<2<<endl;
		}else{
			cout<<1<<endl;
		}
		return 0;
	}
	cout<<"1 2"<<endl;
	l[0]=1,r[0]=2;
	int cnt=2;
	if(n%2==0){
		int p=0;
		while(cnt!=n-2){
			cout<<cnt<<' '<<cnt+2<<endl;
			l[++p]=cnt;
			r[p]=cnt+2;
			cnt+=2;
		}
		cout<<cnt<<' '<<cnt+1<<endl;
		l[++p]=cnt;
		r[p]=cnt+1;
		string s;
		cin>>s;
		bool f=0;
		if(s[0]=='1'){
			if(s[1]=='1'){
				cout<<2<<endl;
			}else{
				cout<<1<<endl;
			}
			return 0;
		}
		int y=s.size()-1;
		if(s[y]=='1'){
			if(s[y-1]=='1'){
				cout<<n-2<<endl;
			}else{
				cout<<n-1<<endl;
			}
			return 0;
		}
		for(int i=1; i<s.size()-1; i++){
			if(s[i]=='1')f=1;
			if(s[i]=='1'){
				if(s[i-1]=='1'){
					cout<<l[i]<<endl;
					return 0;
				}else if(s[i+1]=='1'){
					cout<<r[i]<<endl;
					return 0;
				}else{
					cout<<l[i]+1<<endl;
					return 0;
				}
			}
		}
		if(f==0){
			cout<<n<<endl;
			return 0;
		}
	}else{
		int p=0;
		while(cnt!=n-1){
			cout<<cnt<<' '<<cnt+2<<endl;
			l[++p]=cnt;
			r[p]=cnt+2;
			cnt+=2;
		}
		cout<<cnt<<' '<<cnt+1<<endl;
		l[++p]=cnt;
		r[p]=cnt+1;
		string s;
		cin>>s;
		if(s[0]=='1'){
			if(s[1]=='1'){
				cout<<2<<endl;
			}else{
				cout<<1<<endl;
			}
			return 0;
		}
		int y=s.size()-1;
		if(s[y]=='1'){
			if(s[y-1]=='1'){
				cout<<n-1<<endl;
			}else{
				cout<<n<<endl;
			}
			return 0;
		}
		for(int i=1; i<s.size()-1; i++){
			if(s[i]=='1'){
				if(s[i-1]=='1'){
					cout<<l[i]<<endl;
					return 0;
				}else if(s[i+1]=='1'){
					cout<<r[i]<<endl;
					return 0;
				}else{
					cout<<l[i]+1<<endl;
					return 0;
				}
			}
		}
	}
	return 0;
}