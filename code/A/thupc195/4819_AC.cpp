#include<bits/stdc++.h>
using namespace std;
int n,tp,tq;
int p[200],q[200];
string s,t;

int main(){
	//freopen("A.in","r",stdin);
	cin>>n;
	while(n--){
		tp=tq=0;
		memset(p,0,sizeof(p));
		memset(q,0,sizeof(q));
		cin>>s>>t;
		for(int i=0;i<s.length();i++){
			p[s[i]]++;
		}
		for(int i=0;i<t.length();i++){
			q[t[i]]++;
		}
		int ok=1;
		for(int i='a';i<='z';i++){
			if(p[i]%2!=q[i]%2)ok=0;
		}
		cout<<ok;
	}
}