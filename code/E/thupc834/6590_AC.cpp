#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin>>n;
    int m=(n+1)/2;
    cout<<m<<"\n";
    for(int i=1;i<=m;i++)
	{
        int l=i+1;
        int r=min(i+m,n);
        cout<<l<<" "<<r<<"\n";
    }
    cout.flush();
    string a;
    cin >> a;
    int p;
    int first_1 = a.find('1');
    if (first_1 == -1)
	{
        p = 1;
    }
	else if (a[0] == '1') {
        int first_0= a.find('0');
        if (first_0==-1) 
		{
            p=m + 1;
        } 
		else
		{
            p=first_0 + 1;
        }
    } 
	else
	{
        int z=a.find('1');
        p=m+z+1;
    }
    cout<<p<<"\n";
    cout.flush();
    return 0;
}