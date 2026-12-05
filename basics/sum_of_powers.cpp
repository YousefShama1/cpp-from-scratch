#include<iostream>
#include<math.h>
using namespace std;
double l(int a, int b);
double be(int m);
int main()
{
	double m,b,v,n,dx,sum=0,mum=0;int c=1;
	cin>>n;cin>>b>>v;
for(int g=n+1;g>0;g--)
{
	sum+=(l(n,c-2))*pow(v+1,double(g))*be(c);
	mum+=(l(n,c-2))*pow(b+1,double(g))*be(c);c++;
}
cout<<sum-mum<<endl;
return 0;
}
double l(int a, int b)
{
	int k=1;
	if(b>=0)
	{
		for(int i=a;i>a-b;i--)
			k*=i;return k;
	}
	else if(b==-1)
		return 1.0/(a+1);
}
double be(int m)
{
	double a[100];
	for(int q=0;q<100;q++)
		a[q]=0;a[1]=1;
	for(int u=2;u<=m;u++)
	{
		for(int i=2;i<=u;i++)
			a[u]+=(-a[u+1-i]/double(l(i,i)));
		if(a[u]<0.0000000000001&&a[u]>-0.0000000000001)a[u]=0;
	}
return a[m];
}