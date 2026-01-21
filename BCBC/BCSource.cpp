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

void BCtableBuild(std::ofstream& out, std::ifstream& in) {
	//getline for the input line
	std::string inputLine;
	getline(in, inputLine);
	std::string dittoCheck;
	const int SIZE = 12;
	//array for type shortforms
	std::string sqlShortForms[SIZE] = {
		"cr", //char
		"vc", //varchar
		"in", //int
		"bi", //bigint
		"bl", //bool
		"dt", //date
		"tm", //time
		"yr", //year
		"pk", //primary key
		"fk", //foreign key
		"ck", //composite key
		"**" //end table declaration
	};

	out << "create table `" << inputLine << "` (";

	while (!in.eof()) {
		//store next line
		getline(in, inputLine);
		//enum switch statement

		for (int index = 0; index < SIZE; index++) 
		{
			if (sqlShortForms[index] == inputLine) {
				switch (index) {
				case 0:
					//enter char, next line is its size
					out << "CHAR(";
					getline(in, inputLine);
					out << inputLine << ")," << std::endl;
					break;
				case 1:
					//enter varchar, next line is its size
					out << "VARCHAR(";
					getline(in, inputLine);
					out << inputLine << ")," << std::endl;
					break;
				case 2:
					//enter int
					out << "INT," << std::endl;
					break;
				case 3:
					//enter bigint
					out << "BIGINT," << std::endl;
					break;
				case 4:
					//bool
					out << "BOOL," << std::endl;
					break;
				case 5:
					//date
					out << "DATE," << std::endl;
					break;
				case 6:
					//time
					out << "TIME," << std::endl;
					break;
				case 7:
					//year
					out << "YEAR," << std::endl;
					break;
				case 8:
					//primarykey
					out << "primary key (";
					getline(in, inputLine);
					out << inputLine << ")," << std::endl;
					break;
				case 9:
					//foreign key
					out << "foreign key (";
					//next line (also, save it to paste out if ditto)
					getline(in, inputLine);
					dittoCheck = inputLine;
					out << inputLine << "references";
					getline(in, inputLine);
					out << inputLine << "(";

					//if ditto, same column name, both tables
					if (inputLine == "ditto") {
						out << dittoCheck;
					}
					else {
						out << inputLine;
					}
					out << ")," << std::endl;
					break;
				case 10:
					//composite key
					out << "primary key (";
					//takes next two lines in brackets
					getline(in, inputLine);
					out << inputLine << ",";
					getline(in, inputLine);
					out << inputLine << ")," << std::endl;
					break;
				case 11:
					//end table declaration
					out << ");";
					break;
				default:
					break;
				}
			}
			else {
				//print input line
				out << inputLine;
			}
			//get next line
			getline(in, inputLine);
		}

	}
}