#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <algorithm>
#include <sstream>
#include <climits>
using namespace std;
ofstream fout;

long long stackvalues[100005];
int top = 0;
bool tracesteps = false;
int buoc = 0;
int rongtoken, rongstack;

void showvaluestep(const string& token, const string& note) {
	string nganxep = "";
	for (int i=0; i< top; i++) {
		if(i>0) nganxep += ' ';
		nganxep += to_string(stackvalues[i]);
	}
	fout << left << setw(8) << ++buoc << setw(rongtoken) << token << setw(rongstack) <<(nganxep.empty()? "rong": nganxep )
	     << note << '\n';
}

bool parasenumber( const string& s, long long & x) {
	if (s.empty()) return false;
	size_t i= (s[0]== '-')?1 :0;
	if (i==s.size()) return false;
	for (; i< s.size(); i++) 
	    if (s[i] <'0'||s[i]> '9') return false ;
	    istringstream stream(s);
	    char extra;
	    return (stream >> x ) && !(stream >> extra);
}
bool addsafe (long long a, long long b, long long & r) {
	if((b>0 && a> LLONG_MAX - b)|| (b<0 && a < LLONG_MIN - b)) return false;
	r= a+b; return true;
}
bool subsafe (long long a, long long b, long long & r) {
	if((b<0 && a> LLONG_MAX - b)|| (b>0 && a < LLONG_MIN - b)) return false;
	r= a-b; return true;
}
bool mulsafe (long long a, long long b, long long & r) {
	if (a==0 || b==0) {r =0; return true;
	}
	if ((a==-1 && b == LLONG_MIN)||(b==-1 && a == LLONG_MIN) ) return false;
	if ( a>0){
		if ( b>0 && a> LLONG_MAX/b) return false;
		if ( b<0 && b< LLONG_MIN/a) return false;
		if ( b>0 && a> LLONG_MAX/b) return false;
	}else {
		if ( b>0 && a< LLONG_MIN/b) return false;
		if ( b<0 && a< LLONG_MAX/b) return false;
	}
	r= a*b; return true ;
}
bool powsafe(long long a,  long long exponent, long long & r) {
	if(exponent<0) return false;
	r=1;
	while (exponent >0){
		if (exponent & 1LL){
			long long temp;
			if (!mulsafe(r, a, temp)) return false;
			r=temp;
		}
		exponent >>=1;
		if (exponent >0 ){
			long long temp;
			if (!mulsafe(a, a, temp)) return false;
			a=temp;
	    }
	}
	return true;
}
// IN ND FILE RA MAN HINH
 void inRaManHinh() {
 	fout.close();
 	ifstream f("outest12.txt");
 	cout << f.rdbuf();
 }
 int main (){
 	ifstream fin("intest12.txt");
 	fout.open("outest12.txt");
 	
 	if(!fin.is_open()|| !fout.is_open()) {
 		cout <<" Khong mo duoc file !" ;
 		return 1;
	 }
	 string line ;
	 if(!getline(fin, line) || line.size()> 100000){
	 	fout <<"ERROR: invalid expression\n";
	 		inRaManHinh();
	 		return 0;
	 }
	 tracesteps = line.size() <=100;
	 if (tracesteps) {
	 	rongtoken= max (12, (int)line.size() +2 );
	 	rongstack= max (20, (int)line.size() *2 +2 );
	 	fout << "CAC BUOC TINH GIA TRI HAU TO \n\n";
	 	fout << left<< setw(8) <<"LAN"<< setw(rongtoken)<< "TOKEN"
	 	     << setw(rongstack) << "NGAN XEP" <<" THAO TAC\n" ;
	 	fout << string (25+ rongtoken + rongstack, '-') << '\n';
	 }
	 istringstream input(line);
	 string token;
	 while ( input >> token){
	 	long long value;
	 	string note;
	 	if ( parasenumber(token, value)) {
	 		if (top >= 100005){
	 			fout <<"ERROR: invalid expression\n";
	 			inRaManHinh();
	 		    return 0;
			 }
			 stackvalues[top++] = value;
			 note= "Day" + token + "vao stack";
		 }else if( token == "+"|| token == "-"|| token == "*"|| token == "/"|| token == "^"){
		 	if (top<2){
		 			fout <<"ERROR: invalid expression\n";
	 			    inRaManHinh();
	 		        return 0;
			 }
			 long long b = stackvalues[--top], a = stackvalues[--top], result =0;
			 if (token =="/" && b==0){
			 	fout <<"ERROR: division by zero \n";
	 			inRaManHinh();
	 		    return 0;
			 }
			 bool ok = false;
			 if (token =="+") ok = addsafe(a,b,result);
			 else if (token =="-") ok = subsafe(a,b,result);
             else if (token =="*") ok = mulsafe(a,b,result);
             else if (token =="/") {
             	if (a!= LLONG_MIN || b!= -1){ 
             	result =a / b; ok=true;
				 }
				
		 }else ok = powsafe(a,b,result);
		 if(!ok){
		 	fout <<"ERROR: invalid expression\n";
	 			    inRaManHinh();
	 		        return 0;
		 }
		  stackvalues[top++] = result;
		  ostringstream step;
		  step <<a<< ' '<< token <<' ' << b << " = "<< result;
		  note = step.str();
	 }
	 else {
	 	fout <<"ERROR: invalid expression\n";
	 			    inRaManHinh();
	 		        return 0;
	 }
	 if (tracesteps) showvaluestep ( token,note );
}
	 if (top !=1) fout <<"ERROR: invalid expression\n";
	else {
		if (tracesteps) fout <<" KET QUA: ";
		fout <<stackvalues [0] <<'\n'; 
	}
	fin.close() ;
	inRaManHinh();
	return 0; 
 }
