#include<bits/stdc++.h>
using namespace std;
int c[128];
string A,B;
int main(){
	int T;cin>>T;
	while(T--){
		memset(c,0,sizeof(c));
		cin>>A>>B;
		for(char x:A)c[x]++;
		for(char x:B)c[x]--;
		int f=1;
		for(int i=1;i<128;i++)
			if(c[i]&1)f=0;
		cout<<f;
	}
}