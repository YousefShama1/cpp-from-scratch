#include<iostream>
#include<math.h>
using namespace std;
double l(int a, int b);
double be(int m);
int main()
{
	double m,b,v,n,dx,sum=0,mum=0;int c;
	while(1)
	{
			c=1;
			cout<<"enter order of bernoli numbers\n";cin>>n;
for(int g=n+1;g>0;g--)
{
	if(g==1)cout<<(l(n,c-2))*be(c)<<"\n\n";c++;
}
	}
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