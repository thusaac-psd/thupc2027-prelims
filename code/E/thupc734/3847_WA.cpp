#include<iostream>
using namespace std;
struct node{
	int l,r;
}a[1000005];
int n,tot;
void split(int l,int r)
{
	if(l==r) return;
	int mid=(l+r)/2;
	a[++tot]={l,mid};
	split(l,mid);
	split(mid+1,r);
}
int main()
{
	cin>>n;
	split(1,n);
	cout<<tot<<"\n";
	for(int i=1;i<=tot;i++) cout<<a[i].l<<" "<<a[i].r<<"\n";
	cout.flush();
	string s;
	cin>>s;
	int l=1,r=n;
	for(int i=0;i<tot;i++)
	{
		if(l<=a[i+1].l&&a[i+1].r<=r)
		{
			if(s[i]=='1') l=a[i+1].l,r=a[i+1].r;
			else l=a[i+1].r+1;
		}
	} 
	cout<<l<<"\n";
	return 0;
}