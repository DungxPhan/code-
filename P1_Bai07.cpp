#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

ofstream fout;

int a[10000], n;
int buoc = 0;

string hienthi(int tach) {
	string s = "";
	for ( int j=0; j< n; j++) {
		if (j>0) s += " ";
		if (j == tach) s+= " | ";
		s+= to_string(a[j]);
	}
	if (tach == n) s += " |";
	return s;
}

void inbang(string thaotac, int tach) {
	if ( n>20) return;
	fout << left << setw(10) << buoc++ << setw(48) << thaotac
	     << hienthi(tach) << '\n';
}

void sapxep() {
	for ( int cuoi = n-1; cuoi >0; cuoi--) {
		int doicho = 0;
		for (int j =0; j< cuoi; j++) {
			if (a[j] > a[j+1]) {
				int t = a[j]; a[j] = a[j+1]; a[j+1] =t;
				doicho++;
			}
		}
		inbang("Doi cho " + to_string(doicho) + " cap", cuoi);
		if (doicho ==0) break;
	}
}
// IN ND FILE RA MAN HINH
 void inRaManHinh() {
 	fout.close();
 	ifstream f("outest7.txt");
 	cout << f.rdbuf();
 }
 int main() {
 	ifstream fin("intest7.txt");
 	fout.open("outest7.txt");
 	
 	if(!fin.is_open()|| !fout.is_open()) {
 		cout <<" Khong mo duoc file !" ;
 		return 1;
	 }
 	
 	if(!(fin >> n) || n<1 || n>10000) {
 		fout << "ERROR\n";
 		fin.close();
 		inRaManHinh();
 		return 0;
	 }
	 for ( int i=0; i< n; i++) {
	 	if (!(fin >> a[i]) || a[i] < -1000000000 || a[i] > 1000000000) {
	 		fout <<"ERROR\n";
	 		inRaManHinh();
 		    return 0;
		 } 
	 }
	fout << " CAC BUOC SAP XEP - BUBBLE SORT\n\n" ;
	if (n <=20) {
		
	    fout << left << setw(10) << "LAN"
	         << setw(48) << "THAO TAC" << "TRANG THAI MANG\n";
  	    fout << string(80, '-') << '\n';
  	    inbang("Ban dau", -1);
	    
	} else {
		fout << "n > 20: chi in ket qua de tranh file qua lon.\n";
		
	}
	sapxep();
	fout <<" \n KET QUA : " << hienthi(-1) <<'\n';
		fin.close() ;
	inRaManHinh();
	return 0; 
}
	
