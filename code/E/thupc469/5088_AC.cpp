#include<bits/stdc++.h>
using namespace std;
//string s,t;
//int tong[100];
//void solve(){
//	cin>>s>>t;
//	memset(tong,0,sizeof tong);
//	for(auto c:s){
//		tong[c-'a']^=1;
//	}
//	for(auto c:t){
//		tong[c-'a']^=1;
//	}
//	int res=0;
//	for(int i=0;i<=25;i++){
//		res|=(tong[i]);
//	}
//	cout<<!res;
//}
string s;
int main(){
	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	int len=(n+1)/2;
	for(int i=1;i<=(1+n)/2;i++){
		cout<<i<<" "<<i+len-1<<endl;
	}
	cin>>s;
	bool frt(s[0]=='1');
	bool end(s[(n+1)/2-1]=='1');
	if(frt==0&&end==0){
		cout<<n<<endl;
	}else
	if(frt){
		int res=1;
		while(res<s.size()&&s[res]=='1')res++;
		cout<<res<<endl;
	}else{
		int res=1;
		while(res<s.size()&&s[res]=='0')res++;
		cout<<res+(n+1)/2<<endl;
	}
}