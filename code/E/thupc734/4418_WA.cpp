#include<iostream>
using namespace std;
struct node{
	int l,r;
}a[2000005];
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
	tot=n-1;
	for(int i=1;i<=tot;i++) a[i].l=a[i].r=i;
	cout<<tot<<"\n";
	for(int i=1;i<=tot;i++) cout<<a[i].l<<" "<<a[i].r<<"\n";
	cout.flush();
	string s;
	cin>>s;
	for(int i=0;i<tot;i++)
	{
		if(s[i]=='1')
		{
			cout<<i+1<<"\n";
			return 0;
		}
	}
	cout<<n<<"\n";
	return 0;
}