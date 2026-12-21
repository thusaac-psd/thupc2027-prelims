# Your code here
import sys
n=int(input())
m=(n+1)//2
sys.stdout.flush()
print(m)
query=[]
for i in range(m):
    print(1+i,i+m)
    query.append((1+i,i+m))

sys.stdout.flush()
reply=input().strip()
sys.stdout.flush()
flag0,flag1=False,False
flag=False
for i in range(m):
    if reply[i]=="1" and flag0==True:
        print(query[i][1])
        sys.stdout.flush()
        flag=True
        break
    elif reply[i]=="1" and flag1==False:
        flag1=True
    elif reply[i]=="0" and flag1==True:
        print(query[i][0]-1)
        sys.stdout.flush()
        flag=True
        break
    elif reply[i]=="0" and flag0==False:
        flag0=True

if flag==False:
    if reply[0]=="0":
        print(n)
    else:
        print((n+1)//2)
    sys.stdout.flush()