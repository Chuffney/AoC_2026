//input: [1->9] [*7] [oct] [0->9] [3] [bksp] [*9] [/2] [6]

#include <cstdio>
#include <cstdint>
#include <set>
#include <map>

const unsigned OP_COUNT = 9;

enum Operation
{
    NOP,
    ONE2NINE,
    TIMES7,
    OCTAL,
    ZERO2NINE,
    THREE,
    BACKSPACE,
    TIMES9,
    DIV2,
    SIX
};

void replaceDigit(unsigned& display, unsigned from, unsigned to)
{
    unsigned input = display;
    unsigned pow10 = 1;
    unsigned recombined = 0;

    do
    {
        unsigned digit = input % 10;
        input /= 10;

        if (digit == from)
            digit = to;

        recombined += pow10 * digit;
        pow10 *= 10;
    } while (input != 0);

    display = recombined;
}

void toOctal(unsigned& display)
{
    unsigned input = display;
    unsigned pow10 = 1;
    unsigned recombined = 0;

    while (input != 0)
    {
        unsigned digit = input % 8;
        input /= 8;

        recombined += pow10 * digit;
        pow10 *= 10;
    }

    display = recombined;
}

namespace task1
{
    void nextInstruction(uint8_t* instructions)
    {
        const unsigned maxIdx = SIX;
        bool carry = true;
        for (unsigned i = 0; carry; i++)
        {
            carry = instructions[i] == maxIdx;
            if (carry)
            {
                instructions[i] = ONE2NINE;
            } else
            {
                instructions[i]++;
            }
        }
    }

    unsigned executeInstructions(const uint8_t* instructions)
    {
        unsigned display = 0;

        for (unsigned i = 0; i < 3; i++)
        {
            switch (instructions[i])
            {
                case NOP:
                    break;
                case ONE2NINE:
                    replaceDigit(display, 1, 9);
                    break;
                case ZERO2NINE:
                    replaceDigit(display, 0, 9);
                    break;
                case TIMES7:
                    display *= 7;
                    break;
                case TIMES9:
                    display *= 9;
                    break;
                case DIV2:
                    display /= 2;
                    break;
                case BACKSPACE:
                    display /= 10;
                    break;
                case THREE:
                    display *= 10;
                    display += 3;
                    break;
                case SIX:
                    display *= 10;
                    display += 6;
                    break;
                case OCTAL:
                    toOctal(display);
                    break;
            }
        }

        return display;
    }

    void task1()
    {
        uint8_t instructions[4];
        std::set<unsigned> results = {};

        while (instructions[3] == 0)
        {
            unsigned combination = executeInstructions(instructions);
            results.insert(combination);
            nextInstruction(instructions);
        }

        unsigned sum = 0;
        for (unsigned comb : results)
            sum += comb;

        std::printf("part 1: %d\n", sum);

    }
}

namespace task2
{
    unsigned performOp(unsigned value, Operation opcode)
    {
        unsigned display = value;

            switch (opcode)
            {
                case NOP:
                    break;
                case ONE2NINE:
                    replaceDigit(display, 1, 9);
                    break;
                case ZERO2NINE:
                    replaceDigit(display, 0, 9);
                    break;
                case TIMES7:
                    display *= 7;
                    break;
                case TIMES9:
                    display *= 9;
                    break;
                case DIV2:
                    display /= 2;
                    break;
                case BACKSPACE:
                    display /= 10;
                    break;
                case THREE:
                    display *= 10;
                    display += 3;
                    break;
                case SIX:
                    display *= 10;
                    display += 6;
                    break;
                case OCTAL:
                    toOctal(display);
                    break;
            }

        return display > 9999 ? value : display;
    }

    void resolveNode(std::set<unsigned>& solved, std::set<unsigned>& unsolved, unsigned toSolve)
    {
         for (unsigned i = ONE2NINE; i <= OP_COUNT; i++)
         {
             unsigned opResult = performOp(toSolve, (Operation) i);
             if (solved.find(opResult) == solved.end())
                 unsolved.insert(opResult);
         }
    }

    void task2()
    {
        std::set<unsigned> solved = {};
        std::set<unsigned> unsolved = {};

        unsolved.insert(0);

        while (!unsolved.empty())
        {
            auto firstUnsolvedIt= unsolved.begin();
            unsigned firstUnsolved = *firstUnsolvedIt;

            unsolved.erase(firstUnsolvedIt);
            solved.insert(firstUnsolved);
            resolveNode(solved, unsolved, firstUnsolved);
        }

        unsigned sum = 0;
        for (unsigned node : solved)
            sum += node;

        std::printf("part 2: %d\n", sum);
    }
}

int main()
{
    task1::task1();
    task2::task2();

    return 0;
}
