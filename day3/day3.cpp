#include <fstream>
#include <cstdio>
#include <vector>

int main()
{
    std::ifstream ifs("../day3/input.txt");

    std::vector<std::string> lines = {};

    char tempLine[256];
    while (!ifs.eof())
    {
        ifs.getline(tempLine, 255);
        lines.emplace_back(tempLine);
    }

    unsigned width = lines[0].size(), height = lines.size();
    unsigned maxSquare = std::min(width, height) - 1;

    bool trees[height][width];

    for (unsigned y = 0; y < height; y++)
    {
        for (unsigned x = 0; x < width; x++)
        {
            trees[y][x] = lines[y][x] == '#';
        }
    }

    unsigned counter = 0;

    for (unsigned sideLength = maxSquare; sideLength > 0; sideLength--)
    {
        for (unsigned y = 0; y < height - sideLength; y++)
        {
            for (unsigned x = 0; x < width - sideLength; x++)
            {
                if (trees[y][x] && trees[y][x + sideLength] && trees[y + sideLength][x] && trees[y + sideLength][x + sideLength])
                    counter++;
            }
        }
    }

    std::printf("part 1: %d\n", counter);

    counter = 0;
    for (unsigned sideLength = maxSquare; sideLength > 0; sideLength--)
    {
        for (unsigned skew = 0; skew < sideLength; skew++)
        {
            for (unsigned y = 0; y < height - sideLength; y++)
            {
                for (unsigned x = 0; x < width - sideLength; x++)
                {
                    if (trees[y][x + skew] && trees[y + skew][x + sideLength] && trees[y + sideLength - skew][x] && trees[y + sideLength][x + sideLength - skew])
                        counter++;
                }
            }
        }
    }

    std::printf("part 2: %d", counter);
    return 0;
}
