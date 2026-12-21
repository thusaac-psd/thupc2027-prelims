#include<iostream>
#include<cstring>
using namespace std;
int t,fc[30],pd;
string a,b;
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cin>>t;
	while(t--){
		cin>>a>>b;
		memset(fc,0,sizeof(fc));
		for(auto i:a)
			fc[i-'a']++;
		for(auto i:b)
			fc[i-'a']++;
		pd=1;
		for(int i=0;i<26;i++)
			if(fc[i]&1)
				pd=0;
		cout<<pd;
	}
}