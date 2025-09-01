//============================================================================
// Name        : SantistebanD3.cpp
// Author      : Daniel Santisteban
// Version     :
// Copyright   : Your copyright notice
// Description : PA3
//============================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class SalesHistory{
	private:
	string datesold;
	int amountsold;
	int currentsales=0;

	public:

	void setDate(string a,int b,int c ){
		datesold=a;
		amountsold=b;
		currentsales=c;


	}

	int getsales(){
		return currentsales;
	}
	string getDate(){
		return datesold;
	}
	int getamount(){
		return amountsold;
	}



};

class Products{
	private:
		string productID;
		string name;
		int stock;


	public:
		Products(string a,string b,int c, int d);



		SalesHistory* salesH[10];
		friend int operator+(const Products& p1, const Products& p2) {
		        return p1.stock + p2.stock;
		    }
		friend ostream& operator<<(ostream& os, const Products& p);
		void operator++(int){
				stock+=10;
			}

		 string operator=(string newname){

			name=newname;
			return name;
		}

		Products(const Products& newproduct, string ID){

			productID=ID;
			name=newproduct.name;
			stock= newproduct.stock;
			for(int i=0;i<10;i++){
				salesH[i]=nullptr;
			}
		}

		void addSalesHistory(int a, string b, int c,int d) {
				         if (a >= 0 && a < 10) {
				             if (salesH[a] == nullptr) {
				                 salesH[a] = new SalesHistory();
				             }
				             salesH[a]->setDate(b,c,d);
				         }
				     }

		int operator()(){
			int totals=0;
			  if (salesH[0] == nullptr) {
			            return 0;
			        }

			        for (int i = 0; i < salesH[0]->getsales(); i++) {
			            totals += salesH[i]->getamount();
			        }

			        return totals;
		}


		string getID(){
			return productID;
		}
		string getname(){
			return name;
		}
		int getstock(){
			return stock;
		}


		  int operator[](int index) const {
			  if(salesH[index] == nullptr){
				  return 0;
			  }
			  else{
		        return salesH[index]->getsales();
			  }
		    }


		 ~Products() {
		        for (int i = 0; i < 10; i++) {
		            delete salesH[i];
		        }
		    }


};
	ostream& operator<<(ostream& os, const Products& p) {

		os<<"quantity on hand for product: "<<p.productID<<" item name : "<<p.name<<" is "<<p.stock<<endl;

	return os;

}
Products::Products(string a,string b,int c, int d){

		productID=a;
		name=b;
		stock=c;



}

int main() {
	// file isnt included its meant to read a file that was given for an assignment
	cout<<"please enter file path"<<endl;
	string filepath;
	cin>>filepath;


	ifstream file(filepath);

	if(!file){
		cout<<"error opening file"<<endl;
		return 1;
	}
	else{
		cout<<"file opened"<<endl;
	}
	cout<<endl;
	Products* products[100];


	string line;
	int Index=0;



	while(getline(file,line)){
		string productID;
		string name;
		int stock;
		int numsales;
		string datesold;
		int amountsold;


		productID=line.substr(0,5);
		name=line.substr(5,10);
		stock=stoi(line.substr(15,5));
		numsales=stoi(line.substr(20,2));
		products[Index] = new Products(productID,name,stock,numsales);

		if(numsales>0){
		for(int i =0;i<numsales;i++){

			getline(file,line);
		datesold=line.substr(0,8);
		amountsold=stoi(line.substr(8,11));

		products[Index]->addSalesHistory(i,datesold,amountsold,numsales);

		}
	}
		Index++;
	}


	file.close();
	cout<<"Product data dump"<<endl;
	cout<<endl;

			string lines;
			string letter;
			string item1;
			string item2;

	while(true){
		cout<<"enter transaction: "<<endl;

		getline(cin,lines);

			istringstream iss(lines);
			iss>>letter;
			iss>>item1>>item2;

		if(letter=="L"){
			for(int i=0;i<Index;i++){

				cout<<products[i]->getID()<<"   "<<products[i]->getname()<<"  "<<products[i]->getstock()<<"   ";


				if(products[i]->salesH[0]==nullptr){

					cout<<"0 sales histories"<<endl;

				}
				else{
					cout<<products[i]->salesH[0]->getsales()<<" sales histories"<<endl;

					for(int z=0;z<products[i]->salesH[0]->getsales();z++){

						cout<<"          sales history "<<z+1 <<" - "<<products[i]->salesH[z]->getDate()<<" "<<products[i]->salesH[z]->getamount()<<endl;

					}


				}
				cout<<endl;
				}
			cout<<endl;
				cout<<"there are "<<Index<<" products in the catalog"<<endl;
				cout<<endl;

		}
		else if(letter=="N" && !item1.empty() && !item2.empty()){
			int h3;
			for(int i=0;i<Index;i++){
			if(item1==products[i]->getID()){
									h3=i;
									break;
								}
			}

			products[h3]= new Products(*products[h3],item2);

			cout<<"ItemID at Index "<<h3<<" changed to: "<<products[h3]->getID()<<endl;

		}
		else if(letter=="C" && !item1.empty() && !item2.empty()){
			int h1;
			int h2;
				for(int i=0;i<Index;i++){

					if(item1==products[i]->getID()){
						h1=i;
					}
					else if(item2==products[i]->getID()){
						h2=i;
					}
				}

			if(products[h1]->salesH[0]->getsales()>products[h2]->salesH[0]->getsales()){
				cout<<products[h1]->getname()<<" has more sales."<<endl;

			}
			else if(products[h1]->salesH[0]->getsales()<products[h2]->salesH[0]->getsales()){
				cout<<products[h2]->getname()<<" has more sales."<<endl;
			}
			else if(products[h1]->salesH[0]->getsales()==products[h2]->salesH[0]->getsales()){
				cout<<products[h2]->getname()<<" and "<<products[h1]->getname()<<" have the same amount"<<endl;
			}


		}
		else if(letter=="T" && !item1.empty()){

			for(int i=0;i<Index;i++){
				if(item1==products[i]->getID()){
					cout<<(*products[i])()<<endl;
					break;
				}

			}



		}
		else if(letter=="Q" && !item1.empty()){


			for(int i=0;i<Index;i++){
				if(item1==products[i]->getID()){
					cout<<*products[i]<<endl;
					break;

				}

			}

		}
		else if(letter=="P" && !item1.empty()){
						for(int i=0;i<Index;i++){
									if(item1==products[i]->getID()){
										(*products[i])++;
										cout<<"added 10"<<endl;

									}
						}


					}
		else if(letter=="S" && !item1.empty() && !item2.empty()){
						int h1;
						int h2;
							for(int i=0;i<Index;i++){

								if(item1==products[i]->getID()){
									h1=i;
								}
								else if(item2==products[i]->getID()){
									h2=i;
								}
							}
							int sum= *products[h1]+*products[h2];
							cout<<"Sum of products: "<<products[h1]->getname()<<" and "<<products[h2]->getname()<<" is: "
									<<sum<<endl;


		}
		else if(letter=="R" && !item1.empty() && !item2.empty()){
			for(int i=0;i<Index;i++){
								if(item1==products[i]->getID()){
											*products[i]=item2;
											cout<<"changed name to: "<<products[i]->getname()<<endl;
										}
						}



		}
		else if(letter=="H" && !item1.empty() && !item2.empty()){
			int sh=0;
			int sz=stoi(item2);
			for(int i=0;i<Index;i++){
							if(item1==products[i]->getID()){
								sh=(*products[i])[sz];
								cout<<products[i]->getname()<<" has "<<sh<<" sales histories"<<endl;

							}
			}

		}

		else if(letter=="X"){

			break;
		}
		else{

			cout<<"invalid input"<<endl;
		}
	}




	  for (int i = 0; i < Index; i++) {
	        delete products[i];
	    }
	return 0;
}
