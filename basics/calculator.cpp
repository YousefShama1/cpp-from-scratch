#include <iostream>
#include <stdio.h>
using namespace std;
int pow(int m,int n)
{
	if(n>0)
		return m*pow(m,n-1);
	else if(n<0)
		return (1.0/m)*pow(m,n+1);
	else
		return 1;
}
double power(double x,double k)
{
	long double p,a[100],q,r,d=1,f,d0,d1;
	p=pow(x,int(k));
	for(int i=0;i<100;i++)a[i]=1;
	r=k-(long long int)(k);
	if(r>0)
	{
	q=1.0/r;
	for( int z=0;z<100;z++)
	{
		if(q-int(q)<=0.0000000001)
		{
			a[z]=q;break;
		}
		else
		{
			a[z]=(long long int)(q)+1;
		r=r-(1.0/(int(q)+1));
		q=1.0/r;
		}
		if(a[z]>pow(10.0,9)){a[z]=1;break;}
	}
	for(int e=0;e<100;e++)
	{
		if(a[e]>1)
		{
			d0=1;d1=x;
			while(pow(d,a[e])>(1.000000001*x)||pow(d,a[e])<(0.999999999*x))
		{
			d=(d0+d1)/2;
			if(pow(d,a[e])>x)
				d1=d;
			else
				d0=d;
			}
		
			p*=d;}
	}
	}
	return p;
}
void calculator(double x,char z,double y)
{
	
	if(z=='+')
		cout<<x+y<<endl;
	else if(z=='-')
		cout<<x-y<<endl;
	else if(z=='*')
		cout<<x*y<<endl;
	else if(z=='/')
		cout<<x/y<<endl;
	else if(z=='^')
		cout<<power(x,y)<<endl;
}
int main()
{
	double x,y;char z;
	for(int o=2;o<3&&o>1;o++)
	{
		cout<<"enter the first number\n";cin>>x;
	cout<<"choose one of these operators (+, -, *, /, ^)\n";cin>>z;
	cout<<"enter the second number\n";cin>>y;
	cout<<"the result = ";calculator(x,z,y);
	cout<<"if you want to continue press 1 "<<endl;
	}
	return 0;
}