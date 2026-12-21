#include<bits/stdc++.h>
using namespace std;

int T,x,y,n;
string p,q,s;
stack<char> st;
char top;

void init(){
	s="";
	for (int i=0;i<x-1;i++)  s+=p[i];
	for (int i=y-1;i>=0;i--)  s+=q[i];
	s+=p[x-1];
	n=s.size();
	while (!st.empty())  st.pop();
	top='#';
}

int main(){
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>T;
	while (T--){
		cin>>p>>q;
		x=p.size();
		y=q.size();
		init();
		for (int i=0,len=0;i<n;i++){
			len++;
			if (i==n-1 || s[i+1]!=s[i]){
				if (len%2==1){
					char c=s[i];
					if (c==top){
						if (st.empty())  top='#';
						else{
							top=st.top();
							st.pop();
						}
					}else if (!st.empty() && c==st.top())
						st.pop();
					else{
						st.push(top);
						top=c;
					}
				}
				len=0;
			}
		}
		if (st.empty())  cout<<1;
		else  cout<<0;
	}
	return 0;
}

/*10
a
aaa
ab
ba
abc
ac
aa
bb
a
b
abc
bca
abac
cbbb
aabb
ccdd
ac
df
aaaa
a*/