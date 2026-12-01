#include <iostream>
#include <string>
#include <iomanip>
#include <fstream>
using namespace std;

int CWmark [100][6];
int matrix [100];
string name [100];
int totalStudent = 0;
ifstream inFile;
ofstream outFile;
double CW_contribution [100];
double finalPrediction[100][7]; 
double totalCW = 0;
string grade [7] = { "A", "A-", "B+", "B", "B-", "C+", "C" };
int range[7] = {80, 70, 64, 58, 52, 46, 40};
int weight[6] = {10, 8, 10, 8, 8, 6};


void menu ();
bool data ();
void overall_prediction ();
void individual_result ();
void class_statistic ();
void CW_calculation () ;
void predictionGred (); 
string standing (int);
string risk (int);
string remark(int);
void classCalcul (); 
void studentsRisk ();
void overallPrediction_report ();
void individualResult_report();


int main ()
{
	if (!data())
	{
		cout << "Can't open the file";
		return 0;
	}
	
	CW_calculation();
	predictionGred ();
	
	int option;
	
	do
	{
		
		menu ();
		
		cout << "Enter option: ";
		cin >> option;
		
		switch(option)
		{
			case 1:
				overall_prediction ();
				break;
				
			case 2:
				individual_result ();
				break;
				
			case 3:
				class_statistic ();
				break;
				
			case 4:
				{
					cout << "Generate files\n";
					overallPrediction_report ();
					individualResult_report();
					
					cout << "Files generated successfully.\n";
					break;
				}
				
			default:
				cout <<"wrong option\n";
				break;
			
		}
		
	}
	while (option != 4);
		return 0;
}

void menu()
{
	cout << "-----------------------------------\n";
	cout << "            MENU\n";
	cout << "-----------------------------------\n";
	cout << "(1) Overall result prediction\n";
	cout << "(2) Individual result\n";
	cout << "(3) Class statistic\n";
	cout << "(4) Generate reports and exit\n";
	cout << "===================================\n";
}

bool data ()
{
	bool file;
	
	inFile.open("student.txt");
	
	if (!inFile)
	{
		return false;
	}
	else
	{
		while (inFile >> matrix[totalStudent])
		{
 		   inFile >> ws;   // ws(white space) use to skip space, tab, newline 

  		   getline(inFile, name[totalStudent], '\t');

  			  for (int i = 0; i < 6; i++)
  			  {
  		      inFile >> CWmark[totalStudent][i];
   			  }
  		   totalStudent++;
		}
	}
	inFile.close();
	return true;
}

void overall_prediction ()
{
	CW_calculation ();
	predictionGred ();
	
	int i=0;
	cout << "=============================================================\n";
	cout << "CCA101 FINAL EXAMINATION PREDICTION REPORT\n";
	cout << "=============================================================\n\n";

	cout << left << setw(12)
		 << "ID" << setw(30)
		 << "NAME" << setw(12)
		 << "CW Mark";
	
	for (int j=0; j<7; j++)
	{
		cout << setw(9) << grade[j]<<"\t";
	}
	
	cout << "\n-----------------------------------------------------------------------------\n";

	
	while (i<totalStudent)
	{
		cout << left
             << setw(12) << matrix[i]
             << setw(30) << name[i]
             << fixed << setprecision(2)
             << setw(10) << CW_contribution[i];

		for (int j=0; j<7; j++)
		{
			if (finalPrediction[i][j] <=0 )
			{
				cout <<left<< setw(10) << "Achieved\t";
			}
			else 
			{
				cout <<left<< fixed << setprecision(2) << setw(10) << finalPrediction[i][j] << "\t";
			}
		}	
		
		cout << endl;
		i++;	
	}
	cout << "=============================================================\n\n";

}

void individual_result()
{
	int id;
	bool found = false;
	
	cout << "Enter Matrix Number";
	cin >> id;
	
	int i=0;
	
	while (i<totalStudent && !found)
	{
		if (matrix[i] == id)
		{
			found = true;
			cout << "\n===============================================================\n";
			cout << "CCA101 STUDENT PERFORMANCE REPORT\n";
			cout << "===============================================================\n\n";
			
			cout << "Student ID   : " << matrix[i] << endl;
			cout << "student Name : " << name[i] << endl;
			
			cout << "\n-------------------------------------------------------------\n";
			cout << "COURSEWORK PERFORMANCE\n";
			cout << "-----------------------------------------------------------------------------\n";

			for (int j=0; j<6; j++)
			{
				if (j==0)
				{
					cout << "CW1 - Test 1                   : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==1)
				{
					cout << "CW2 - Timed Programming 1      : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j == 2)
				{
					cout << "CW3 - Test                     : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j == 3)
				{
					cout << "CW4 - Timed Programming 2      : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==4)
				{
					cout << "CW5 - Report-Based Programming : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==5)
				{
					cout << "CW6 - Weekly Programming       : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
			}
			
			cout << "Coursework Contribution (50%)  : "  << fixed << setprecision(2) << CW_contribution[i] << endl;
			
			cout << "-----------------------------------------------------------------------------\n";
			cout << "FINAL EXAMINATION PREDICTION\n";
			cout << "-----------------------------------------------------------------------------\n\n";

			cout << left << setw(15)
				 << "Target Grade" << setw(22)
				 << "Target Overall Mark"
				 << "Required Final Exam Mark\n";
				 
			for (int m=0; m<7; m++)
			{
				cout << left << setw(15) << grade[m]
                     << setw(22) << range[m];
                     
				if (finalPrediction[i][m] <= 0)
				{
					cout << "Achieve";
				}
                else 
				{
					cout << fixed << setprecision(2) << setw(10) << finalPrediction[i][m] << "\t";
				}
				cout << endl;
			}
			
			cout << "\n-----------------------------------------------------------------------------\n";
	 		cout << "PERFORMANCE STATUS\n";
	 		cout << "-----------------------------------------------------------------------------\n";
				 
			cout << "Current Standing : " << standing (i) << endl;
			cout << "Risk Category    : " << risk (i) << endl ;
			
			cout << "Remarks:\n" << remark(i)<< "\n\n"; 
		}
		i ++;
	}
	
	if (!found)
	{
		cout << "\nStudnet ID not found!\n";
	}
}

void class_statistic ()
{
	cout << "===============================================================\n";
	cout << "                      CCA101 STATISTIC\n";
	cout << "===============================================================\n";
	
	cout << "\nTotal Student : " << totalStudent << endl;
	
	classCalcul ();
	
	studentsRisk ();
	cout << endl;
}

void CW_calculation ()
{
	totalCW = 0; // reset total 
	int i=0;
	
	while (i<totalStudent)
	{
		CW_contribution[i] = 0;
		
		for (int j=0; j<6; j++)
		{
			CW_contribution[i] += (CWmark[i][j])*(weight[j])/100.0;
		}
		
		totalCW=totalCW + CW_contribution[i];
		i++;
	}
}

void predictionGred ()
{
	int i=0;
	
	while(i<totalStudent)
	{
		for (int j=0;j<7; j++)
		{
			finalPrediction[i][j] = (range[j] - CW_contribution[i]) / 0.5;
		}
		i++;
	}
}

string standing (int index)
{
	double test = CW_contribution[index];
	
	if (test >= 40)
	{
		return "Excelllent";
	}
	else if (test >= 35)
	{
		return "Good";
	}
	else if (test >= 25)
	{
		return "Average";
	}
	else 
	{
		return "Weak";
	}
}

string risk (int index)
{
	double paperGet_C = finalPrediction[index][6];
	
	if (paperGet_C >= 70)
	{
		return "Critical risk";
	}
	else if (paperGet_C >= 55)
	{
		return "High risk";
	} 
	else if (paperGet_C >= 45)
	{
		return "Moderate risk";
	}
	else 
	{
		return "Low risk";
	}
}

string remark (int index)
{
	double paper_C = finalPrediction[index][6];
	
	if (paper_C <=0)
	{
		return "You are performing well in the coursework component. Securing a pass or a grade C is already guaranteed based on your current coursework performance.";
	}
	else 
	{
		return "You need to improve your performance. Passing is not achievable based on the current coursework mark.";
	}
}

void classCalcul()
{
	 if (totalStudent == 0)
    {
        cout << "No student data available.\n";
        return;
    }
	
	int i=0;
	double highCW = CW_contribution[0];
	double lowestCW = CW_contribution[0];
	
	double AVG_CW = totalCW / totalStudent;
	
	cout << "Average Course Work Contribution This Class : " << fixed << setprecision(2) << AVG_CW << endl; 

	while (i<totalStudent)
	{
		if(CW_contribution[i] > highCW)
		{
			highCW = CW_contribution[i];
		}
		if (CW_contribution[i] < lowestCW)
		{
			lowestCW = CW_contribution[i];
		}
		i++;
	}
	
	cout << "The Highest Course Work Contribution : " << fixed << setprecision(2) << highCW << endl;
	cout << "The Lowest Course Work Contribution  : " << fixed << setprecision(2) << lowestCW << endl;
}

void studentsRisk ()
{
	int exellents =0;
	int goods =0;
	int average =0;
	int weak =0;
	int i=0;
	
	while (i<totalStudent)
	{
		if(CW_contribution[i]>=40)
		{
			exellents ++;
		}
		else if (CW_contribution[i]>=35)
		{
			goods ++;
		}
		else if (CW_contribution[i]>=25)
		{
			average ++;
		}
		else 
		{
			weak ++;
		}
		i++;
	}
	
	cout << "\nSTUDENT PERFORMANCE\n";
	
	cout << "Total Exellent Students : " << exellents << endl;
	cout << "Total Good Students     : " << goods << endl;
	cout << "Total Average Students  : " << average << endl;
	cout << "Total Weak Students     : " << weak << endl;
	
}

void overallPrediction_report ()
{
	outFile.open("prediction_report.txt");
	
	int i=0;
	outFile << "=============================================================\n";
	outFile << "CCA101 FINAL EXAMINATION PREDICTION REPORT\n";
	outFile << "=============================================================\n\n";

	outFile << left << setw(12)
		 << "ID" << setw(30)
		 << "NAME" << setw(10)
		 << "CW Mark";
		 
	for (int j=0; j<7; j++)
	{
		outFile << setw(9) << grade[j] << "\t";
	}
	
	outFile << endl;
	outFile << "----------------------------------------------------------------------------------------------------------------------------------------------------------\n";

	
	while (i<totalStudent)
	{
		outFile << left
             << setw(12) << matrix[i]
             << setw(30) << name[i]
             << fixed << setprecision(2) 
             << setw(10) << CW_contribution[i];

		for (int j=0; j<7; j++)
		{
			if (finalPrediction[i][j] <=0)
			{
				outFile << setw(10) <<  "Achieved\t";
			}
			else 
			{
				outFile << fixed << setprecision(2) << setw(9) << finalPrediction[i][j] << "\t";
			}
		}	
		
		outFile << endl;
		i++;	
	}
	outFile << "=========================================================================================================================================================\n\n";
	
	outFile.close();
}

void individualResult_report()
{
	int i=0;
	
	while (i<totalStudent)
	{
		string id = to_string(matrix[i]) + ".txt";
		outFile.open(id.c_str());
		
			outFile << "===============================================================\n";
			outFile << "CCA101 STUDENT PERFORMANCE REPORT\n";
			outFile << "===============================================================\n\n";
			
			outFile << "Student ID   : " << matrix[i] << endl;
			outFile << "student Name : " << name[i] << endl;
			
			outFile << "\n-------------------------------------------------------------\n";
			outFile << "COURSEWORK PERFORMANCE\n";
			outFile << "-----------------------------------------------------------------------------\n";

			for (int j=0; j<6; j++)
			{
				if (j==0)
				{
					outFile << "CW1 - Test 1                   : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==1)
				{
					outFile << "CW2 - Timed Programming 1      : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j == 2)
				{
					outFile << "CW3 - Test                     : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j == 3)
				{
					outFile << "CW4 - Timed Programming 2      : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==4)
				{
					outFile << "CW5 - Report-Based Programming : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
				else if (j==5)
				{
					outFile << "CW6 - Weekly Programming       : "  << fixed << setprecision(2) << CWmark[i][j] << endl;
				}
			}
			
			outFile << "Coursework Contribution (50%)  : "  << fixed << setprecision(2) << CW_contribution[i] << endl;
			
			outFile << "-----------------------------------------------------------------------------\n";
			outFile << "FINAL EXAMINATION PREDICTION\n";
			outFile << "-----------------------------------------------------------------------------\n\n";

			outFile << left << setw(15)
				 << "Target Grade" << setw(22)
				 << "Target Overall Mark"
				 << "Required Final Exam Mark\n";
				 
			for (int m=0; m<7; m++)
			{
				outFile << left << setw(15) << grade[m]
                  	    << setw(22) << range[m];
				
				 if (finalPrediction[i][m] <= 0)
				{
					outFile <<  "Achieved";
				}
                else 
				{
					outFile << fixed << setprecision(2) << setw(10) << finalPrediction[i][m] << "\t";
				}
			outFile << endl;
			}
			
			outFile << "\n-----------------------------------------------------------------------------\n";
	 		outFile << "PERFORMANCE STATUS\n";
	 		outFile << "-----------------------------------------------------------------------------\n";
				 
			outFile << "Current Standing : " << standing (i) << endl;
			outFile << "Risk Category    : " << risk (i) <<endl;
			
			outFile << "Remarks:\n" << remark(i) << endl; 
			
			outFile.close();
			i++;
		}

}
