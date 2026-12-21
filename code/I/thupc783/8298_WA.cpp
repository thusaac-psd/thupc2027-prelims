#include <iostream>
using namespace std;
long t,tmp;
long sx[3];
long sy[3];
long tx[3];
long ty[3];
long m[3];
long n[3];
long cx,cy,rx,ry;
long ans[3][3] = {{1,3,2},{3,2,1},{2,1,3}};
int main()
{
    cin>>t;
    while(t--)
    {
        for(long i = 0;i < 3;i++)
            cin>>sx[i]>>sy[i];
        for(long i = 0;i < 3;i++)
            cin>>tx[i]>>ty[i];/*
        for(long i = 0;i < 3;i++)
        {
            sx[i]+=1e9+7;
            sy[i]+=1e9+7;
            tx[i]+=1e9+7;
            ty[i]+=1e9+7;
        }*/
        cx = sx[1+tmp]-sx[0+tmp];
        cy = sy[1+tmp]-sy[0+tmp];
        rx = sx[2+tmp]-sx[1+tmp];
        ry = sy[2+tmp]-sy[1+tmp];
        for(long i = 0;i < 3;i++)
        {
            m[i] = (cx*ty[i]-rx*tx[i])/(cx*ry-rx*cy);
            n[i] = (ty[i]-m[i]*ry)/rx;
        }
        for(long i = 0;i < 3;i++)
            if(n[i]*rx+m[i]*ry != ty[i]||n[i]*cx+m[i]*cy != tx[i])
                goto out;
        if((m[0] == m[1]&&m[1] == m[2])||(n[0] == n[1]&&n[1] == n[2]))
            goto out;
        if(n[0]-n[1]>1||n[0]-n[1]<-1||n[0]-n[2]>1||n[0]-n[2]<-1||n[2]-n[1]>1||n[2]-n[1]<-1)
            goto out;
        if(m[0]-m[1]>1||m[0]-m[1]<-1||m[0]-m[2]>1||m[0]-m[2]<-1||m[2]-m[1]>1||m[2]-m[1]<-1)
            goto out;
        //for(long i = 0;i < 3;i++)
        //    cout<<ans[n[i]%3][m[i]%3]<<endl;
        for(long i = 0;i < 3;i++)
            if(ans[n[i]%3][m[i]%3] != i+1)
                goto out;
        cout<<"yes"<<endl;
        continue;
        out:;
        cout<<"no"<<endl;
    }
    return 0;
}
//long long