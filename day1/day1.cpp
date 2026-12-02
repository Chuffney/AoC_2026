#include <map>
#include <iostream>
#include <fstream>

int main()
{
    std::ifstream ifs = std::ifstream ("../day1/input.txt");
    std::map<unsigned, unsigned> occurrences = {};

    unsigned id;
    while (ifs >> id) occurrences[id]++;

    unsigned result = 1;
    for (unsigned i = 0; i < 3; i++)
    {
        unsigned maxId;
        unsigned maxVal = 0;
        for (auto const& pair : occurrences)
        {
            if (pair.second > maxVal)
            {
                maxId = pair.first;
                maxVal = pair.second;
            }
        }

        occurrences.erase(maxId);
        result *= maxId;
    }

    std::printf("part one: %d\n", result);


    result = 1;
    for (unsigned i = 0; i < 3; i++)
    {
        unsigned minId;
        unsigned minVal = -1;
        for (auto const& pair : occurrences)
        {
            if (pair.second < minVal)
            {
                minId = pair.first;
                minVal = pair.second;
            }
        }

        occurrences.erase(minId);
        result *= minId;
    }
    std::printf("part two: %d\n", result);
    return 0;
}
