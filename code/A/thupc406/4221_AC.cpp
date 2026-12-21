#include<bits/stdc++.h>
using namespace std;
int t;
char a[1000006],b[1000005];
int cnta[30],cntb[30];
vector<int>ans;
int main()
{
	scanf("%d",&t);
	while(t--)
	{
		for(int i=0;i<=27;i++)
			cnta[i]=cntb[i]=0;
		cin>>a;
		cin>>b;
		int n=strlen(a);
//		cout<<"n=a"<<
		for(int i=0;i<n;i++)
			cnta[a[i]-'a']++;
		n=strlen(b);
		for(int i=0;i<n;i++)
			cntb[b[i]-'a']++;
		bool flag=1;
		for(int i=0;i<26;i++)
			if(cnta[i]%2!=cntb[i]%2)
			{
				flag=0;
				break;
			}
		ans.push_back(flag);
	}
	for(auto it:ans)
		cout<<it;
	cout<<"\n";
	return 0;
}