#include <iostream>
#include <vector>
#include<queue>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

//check if we can get the target using + and * from left to right
bool CanSolve(long long int Target, vector<long long int> vNumbers)
{
	queue <long long int> q;
	q.push(vNumbers[0]);

	for (int i = 1; i < vNumbers.size(); i++)
	{

		int size = q.size();

		while (size !=0)
		{
			long long cur = q.front();
			q.pop();

			q.push(cur + vNumbers[i]);// try adding
			q.push(cur * vNumbers[i]); //try multiplying

			size--;
		}
	}
	while (!q.empty())
	{
		if (q.front() == Target)
			return true;//find it
		q.pop();
	}
	return false;// not find
}

// split string and convert to int
vector<long long int> Split(string s) 
{
	vector<long long int> result;
	stringstream ss(s);
	string temp;
	while (ss >> temp)
	{
		result.push_back(stoll(temp));
	}
	return result;
}

int main()
{
	long long int Total = 0;

	ifstream inputFile("input.txt");


	string line;
	while (getline(inputFile, line)) 
	{
		if (line.empty()) 
			continue;

		int ColonPos = line.find(':');
		long long target = stoll(line.substr(0, ColonPos)); // get target

		string rest = line.substr(ColonPos + 1);
		

		vector<long long int> Numbers = Split(rest);// get numbers

		if (CanSolve(target, Numbers))
		{
			Total += target; // add to total if possible
		}          

	}
                                                                                    
	cout << Total;
}
