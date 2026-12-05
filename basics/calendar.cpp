#include <iostream>
#include <stdio.h>
#include <string>
#include <stdlib.h>
using namespace std;
int monthTab(int x,int y)
{
	double t;int c=0;
	double tab[12]={0,3,3,6,1,4,6,2,5,0,3,5};
	if(y%4==0)
	{
		for(int i=2;i<12;i++)tab[i]+=1;
	}
	if(y<2012)
	{
		for(int s=y;s<2012;s++)if(s%4==0)c--;
	}
	else
	{
		for(int s=2012;s<y;s++)if(s%4==0)c++;
	}
	t=(y-2012)+c;
	for(int z=0;z<12;z++)
	{
		tab[z]+=t;
		while(tab[z]>=7||tab[z]<0)
		{
			if(tab[z]>=7)
				tab[z]-=7;
			else 
				tab[z]+=7;
		}
	}
	return tab[x];
}
int main()
{
	int ts,TAPS,g1,w=1,co,t,k,x,l,y,m[12]={31,28,31,30,31,30,31,31,30,31,30,31};string v;
	string M,Months[12]={"January","February","March","April","May","June","July","August","September","October","November","December"};
	string MN[12]={"1","2","3","4","5","6","7","8","9","10","11","12"};
	string MS[12]={"january","february","march","april","may","june","july","august","september","october","november","december"};
	string MA[12]={"Jan","Feb","Mar","Apr","May","Jun","Jul","Aug","Sep","Oct","Nov","Dec"};
	string MAS[12]={"jan","feb","mar","apr","may","jun","jul","aug","sep","oct","nov","dec"};
	string M2[12]={"Ja","Fe","Ma1","Ap","Ma2","Ju1","Ju2","Au","Se","Oc","No","De"};
	string M2S[12]={"ja","fe","ma1","ap","ma2","ju1","ju2","au","se","oc","no","de"};
	string MF[12]={"J1","F","M1","A1","M2","J2","J3","A2","S","O","N","D"};
	string MFS[12]={"j1","f","m1","a1","m2","j2","j3","a2","s","o","n","d"};
	while(w>0)
	{
		w=0;cout<<"enter the year\n";cin>>y;if(y<0)y++;x=12;co=0;k=1;
	while(x>11||x<0)
	{
		cout<<"enter the month ";if(co>0)cout<<"again";cout<<endl;cin>>M;
	for(int q=0;q<12;q++)
		if(M==Months[q]||M==MN[q]||M==MS[q]||M==MA[q]||M==MAS[q]||M==M2[q]||M==M2S[q]||M==MF[q]||M==MFS[q])x=q;
	if(x>11)
		cout<<"invalid month\n";co++;
	}
	
	while(k>0)
	{
		cout<<"\n\n\t\t\t\t"<<"--------------------------"<<endl;
		cout<<"\t\t\t\t     "<<Months[x]<<"   ";
		if(y>0)
			cout<<y<<endl;
		else
			cout<<y-1<<endl;
		cout<<"\t\t\t\t"<<"--------------------------"<<endl;
		cout<<"\t\t\t\tS   M   T   W   T   F   S"<<endl;
		k=0;
		if(y%4==0)
			m[1]=29;
		else
			m[1]=28;
		cout<<"\t\t\t\t";
		TAPS=monthTab(x,y);
		for(l=1;l<=TAPS;l++)
		cout<<"    ";
		for(int b=1;b<=m[x];b++)
		{
			if(b<10)cout<<0;
			cout<<b<<"  ";
			if((b+TAPS)%7==0)
			{
					cout<<endl<<"\t\t\t\t";
					if(b+1<10)
					{
						cout<<0;
						cout<<b+1<<"  ";b++;
					}
			}
		}
		cout<<endl<<endl;
#ifdef _WIN32
		system("color 1F");
#endif
		cout<<"\t  Press 'n' to Next, Press 'p' to Previous, press 's'";
		cout<<endl<<"\t  to search for specific date and press 'q' to Quit:  ";g1=1;
		while(g1>0)
		{
		cin>>v;cout<<endl;
		if(v=="n"||v=="N")
		{
			k++;x++;if(x>11){x-=12;y+=1;}g1--;
		}
		else if(v=="P"||v=="p")
		{
			k++;x--;if(x<0){x+=12;y-=1;}g1--;		
		}
		else if(v=="S"||v=="s")
			{w++;g1--;}
		else if(v=="Q"||v=="q")
		{
			g1--;cout<<"\n\t\t-------------------------- end of calender --------------------------\n";
			cout<<"\n\t\t\t---------------------- thanks ----------------------\n";
		}
		else
		{
			cout<<"invalid input\n"<<"again   Press 'n' to Next, Press 'p' to Previous, press 's' ";
			cout<<endl<<"\tto search for specific date and press 'q' to Quit:\n";
		}
		}
	}
	}
	return 0;
}