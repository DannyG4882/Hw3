#include <iostream>
#include <fstream>
#include <vector>
#include <cstdlib>
using namespace std;

struct Line
{
    bool valid;
    int tag;
};

int main(int argc, char* argv[])
{
    if (argc != 4)
    {
        cout << "Wrong number of arguments." << endl;
        return 1;
    }

    int numEntries = atoi(argv[1]);
    int assoc = atoi(argv[2]);
    int numSets = numEntries / assoc;

    ifstream inFile(argv[3]);
    ofstream outFile("cache_sim_output");

    if (!inFile)
    {
        cout << "Could not open input file." << endl;
        return 1;
    }

    vector<vector<Line>> cache(numSets);

    int addr;

    while (inFile >> addr)
    {
        int index = addr % numSets;
        int tag = addr / numSets;

        bool found = false;

        for (int i = 0; i < cache[index].size(); i++)
        {
            if (cache[index][i].valid == true && cache[index][i].tag == tag)
            {
                found = true;
                break;
            }
        }

        if (found)
        {
            outFile << addr << " : HIT" << endl;
        }
        else
        {
            outFile << addr << " : MISS" << endl;

            Line temp;
            temp.valid = true;
            temp.tag = tag;

            if (cache[index].size() < assoc)
            {
                cache[index].push_back(temp);
            }
            else
            {
                cache[index].erase(cache[index].begin());
                cache[index].push_back(temp);
            }
        }
    }

    inFile.close();
    outFile.close();

    return 0;
}
