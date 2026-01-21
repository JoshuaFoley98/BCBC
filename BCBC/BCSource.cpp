#include <iostream>
#include <string>
//#include <iomanip>
#include <fstream>
//#include <ctime>
//#include <windows.h>


//Project title: BracketCommaBracketComma
//Author Name: Josh Foley

void BCbuilder(std::ofstream& /*output*/, std::ifstream& /*input*/);
void BCtableBuild(std::ofstream& /*output*/, std::ifstream& /*input*/);

int main()
{
	/*
	inputs:
	string for the input file name
			entered by user
	ofstream for file output
	ifstream for file input
	*/
	std::string inFileName;
	std::string outFileName;

	std::cout << "What is the name of your input file? ";
	getline(std::cin, inFileName);;

	outFileName = "BCBCOut.txt";
	std::ofstream fout(outFileName);
	std::ifstream fin(inFileName);

	//checking to see if files are open
	if (!fin.is_open()) {
		std::cout << "intput stream cannot open " << std::endl;
		system("pause");
		exit(-1);
	}
	if (!fout.is_open()) {
		std::cout << "output stream cannot open" << std::endl;
		system("pause");
		exit(-1);
	}

	//processing
	//output
	BCbuilder(fout, fin);
	fout << std::endl;

	system("type BCBCOut.txt");
	system("pause");
}

void BCbuilder(std::ofstream& out, std::ifstream& in) {
	//declare inputline and store the first line of input into it 
	std::string inputLine;
	getline(in, inputLine);

	out << "INSERT INTO " << inputLine << " VALUES " << std::endl << "(";

	//get the next line from input first piece of data 
	//we're doing this here to get rid of unneded commas
	getline(in, inputLine);
	out << inputLine;


	while (!in.eof()) {
		//store next line of input
		getline(in, inputLine);

		//if inputLine includes something that's not a number, put quotes before/after

		//close row if ++
		if (inputLine == "++") {
			out << " )," << std::endl << "(";
			//repeated getline to reduce extra comma when starting new row
			getline(in, inputLine);
			out << inputLine;
		}

		//close insertion if **
		else if (inputLine == "**") {
			out << " ); " << std::endl;
		}
		
		//otherwise, comma then inputline
		//comma before to reduce added commas
		else {
			out << " , " << inputLine;
		}
	}
}

void BCtableBuild(std::ofstream& /*output*/, std::ifstream& /*input*/) {
	//getline for the input line

	//check for the various SQL-related characters that don't need to be in BCBC

	//assuming it's not amongst those characters, structure table creation
	
	/*type shortforms:*/
	/*
		char - cr
		varchar - vc
		int - in
		bigint - bi
		bool - bl
		date - dt
		time - tm
		year - ym
	*/
}