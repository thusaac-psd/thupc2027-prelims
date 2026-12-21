#include<iostream>
#include<string>
using std::cin,std::cout;
int n;
int main(){
	cin.tie(nullptr)->sync_with_stdio(false);
	cin>>n;
	n=(n+1)/2;
	cout<<n<<'\n';
	for(int i=1;i<=n;i++) cout<<i<<' '<<i+n-1<<'\n';
	cout<<std::flush;
	std::string s;
	cin>>s;
	if(s[0]=='0'&&s[n-1]=='0'){
		cout<<2*n<<'\n';
	}else if(s[0]=='0'){
		for(int i=0;i<n;i++)if(s[i]=='1'){
			cout<<n+i<<'\n';
			return 0;
		}
	}else{
		for(int i=0;i<n;i++)if(s[i]=='0'){
			cout<<i<<'\n';
			return 0;
		}
		cout<<n<<'\n';
	}
	return 0;
}