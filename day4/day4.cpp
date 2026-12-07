#include <cstdio>
#include <fstream>
#include <vector>
#include <cstdint>

static const char* const availableLetters = "roygbv";
static const unsigned letterCount = 6;


uint8_t getUniqueLetters(const std::string& line)
{
    uint8_t result = 0;
    for (unsigned i = 0; i < letterCount; i++)
    {
        char checkedChar = availableLetters[i];
        for (const char c : line)
        {
            if (c == checkedChar)
            {
                result |= 1 << i;
                break;
            }
        }
    }

    return result;
}

bool instructionFitsCode(const std::string& instruction, const std::string& code)
{
    for (unsigned i = 0; i < code.length(); i++)
    {
        char cInstr = instruction[i % instruction.length()];
        if (code[i] != '?' && cInstr != code[i])
            return false;
    }

    return true;
}

void nextInstruction(uint8_t* instruction, const std::string& occurringLetters)
{
    const unsigned maxIdx = occurringLetters.length();
    bool carry = true;
    for (unsigned i = 0; carry; i++)
    {
        if (instruction[i] == maxIdx)
        {
            instruction[i] = 1;
            carry = true;
        } else
        {
            instruction[i]++;
            carry = false;
        }
    }
}

unsigned compileString(uint8_t* codes, char* str, const std::string& occurringLetters)
{
    unsigned codeLength;
    for (unsigned i = 0; ; i++)
    {
        if (codes[i] == 0)
        {
            str[i] = '\0';
            codeLength = i;
            break;
        }
        str[i] = occurringLetters[codes[i] - 1];
    }
    return codeLength;
}

int main()
{
    std::ifstream ifs("../day4/input.txt");

    char tempLine[16];
    std::vector<std::string> lines = {};
    while (!ifs.eof())
    {
        ifs.getline(tempLine, 15);
        lines.emplace_back(tempLine);
    }

    unsigned cost = 0;
    unsigned totalLength = 0;

    for (const std::string& line : lines)
    {
        totalLength += line.length();

        uint8_t uniqueLetters = getUniqueLetters(line);
        if ((uniqueLetters & uniqueLetters - 1) == 0)
        {
            cost++;
            continue;
        }

        std::string occurringLetters = {};
        for (unsigned i = 0; i < letterCount; i++)
        {
            if (uniqueLetters & 1 << i)
                occurringLetters.append(1, availableLetters[i]);
        }

        uint8_t testCase[16] = {};
        testCase[0] = 1;
        testCase[1] = 1;
        char testString[16];

        unsigned codeLength = compileString(testCase, testString, occurringLetters);;
        while(!instructionFitsCode(testString, line))
        {
            codeLength = compileString(testCase, testString, occurringLetters);

            nextInstruction(testCase, occurringLetters);
        }

        cost += codeLength;
    }

    std::printf("part 1: %d\n", cost);

    std::string combined = {};
    combined.reserve(totalLength * 2);
    for (const std::string& line : lines)
    {
        combined.append(line);
    }
    for (unsigned charIdx = combined.length(); charIdx < totalLength * 2; charIdx++)
    {
        combined.push_back('?');
    }

    for (unsigned stride = 1; stride < totalLength; stride++)
    {
        for (unsigned colIdx = 0; colIdx < stride; colIdx++)
        {
            char colChar = '?';
            for (unsigned cellIdx = colIdx; cellIdx < totalLength; cellIdx += stride)
            {
                char checkedChar = combined[cellIdx];
                if (checkedChar != colChar && checkedChar != '?' && colChar != '?')
                    goto nextStride;

                colChar = checkedChar;
            }
        }

        std::printf("part 2: %d\n", stride);
        break;

    nextStride:
        continue;
    }
    return 0;
}
