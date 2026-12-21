#include<bits/stdc++.h>
using namespace std;
struct qujian{
	int l,r;
} q;
int cnt=0;
vector<qujian> v;
//void fdx(int s,int len)//起始点，长度
//{
//	if(len==1||len==2) return; 
//	if(len==6)
//	{
//		q.l=s+1;q.r=s+4;
//		v.push_back(q);cnt++;
//		q.l=s+2;q.r=s+3;
//		v.push_back(q);cnt++;
//		return;
//	}
//	int len1=len/2;
//	q.l=s+len1/2;
//	q.r=s+len1-1+(len1+1)/2;
//	v.push_back(q);
//	cnt++;
//	fdx(s,len1);
//	fdx(s+len1,len-len1);
//} 
int main()
{
	int n;
	cin>>n;
	cout<<(n+1)/2<<endl;
	for(int i=1;i<=(n+1)/2;i++)
	{
		q.l=i;q.r=i+(n+1)/2-1;
		v.push_back(q);
	}
	for(int i=0;i<v.size();i++)
	{
		cout<<v[i].l<<' '<<v[i].r<<endl;
	}
	
	string s0;
	int ansl=1,ansr=n;
	cin>>s0;
	for(int i=0;i<s0.size();i++)
	{
		if(s0[i]=='1')
		{
			ansl=max(ansl,v[i].l);
			ansr=min(ansr,v[i].r);
		}
		else
		{
			if(v[i].l-1>=ansl) ansr=min(ansr,v[i].l-1);
			if(v[i].r+1<=ansr) ansl=max(ansl,v[i].r+1);
		}
	}
	if(ansl==ansr) cout<<ansr;
	return 0;
}