#include<bits/stdc++.h>
using namespace std;
int n,tp,tq;
char p[1000010],q[1000010];
string s,t;

int main(){
	cin>>n;
	while(n--){
		tp=tq=0;
		cin>>s>>t;
		for(int i=0;i<s.length();i++){
			p[++tp]=s[i];
			while(tp>2){
				if(p[tp]==p[tp-2]){
					p[tp-2]=p[tp-1];
					tp-=2;
				}
				else break;
			}
		}
		for(int i=0;i<t.length();i++){
			q[++tq]=t[i];
			while(tq>2){
				if(q[tq]==q[tq-2]){
					q[tq-2]=q[tq-1];
					tq-=2;
				}
				else break;
			}
		}
		if(tp!=tq){
			cout<<0;
			continue;
		}
		int ok=1;
		for(int i=1;i<=tp;i++){
			if(p[i]==q[i])continue;
			if(i==tp){
				ok=0; break;
			}
			if(p[i+1]==p[i] && q[i+1]==q[i]){
				i++; continue;
			}
			if(p[i+1]==q[i] && q[i+1]==p[i]){
				i++; continue;
			}
			if(i==tp-1){
				ok=0;break;
			}
			if(p[i]==q[i+2] && p[i+1]==q[i] && p[i+2]==q[i+1]){
				i+=2; continue;
			}
			ok=0; break;
		}
		cout<<ok;
	}
}