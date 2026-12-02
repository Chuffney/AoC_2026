#include <cstdint>
#include <cstdio>

static int8_t positions[128];
static const unsigned PERIOD = 6;

static uint8_t distanceToNext(char current, char next)
{
    int8_t diff = positions[next] - positions[current];
    return diff > 0 ? diff : diff + PERIOD;
}

void part1()
{
    const char* program = "bbgorbobbobvbbrgrvrroovoovvgggooovbogboobvoogroorrvbgborgrorroogboobvoboroovrobbovgbovrborooroboorobgoorrbbvoobboogrrvbrgbvoboogbvbvrboroogovrgggrorgbooogboogrrovooovbbogvorbgobgrvggbogbvorvvgbbboborbbgovroogoogoorgoovgbgbvrorrorbovrogrgvrrooogoooggvoovovborgogroboorbbgggrooroorrorbgobrbrgbbogbrbogrrorgrvrroovvbbobgbogoorggborooooogbgvrbobbooovrgrbvrorgovbovbgbvggrogrrbgovvrgbovorvgbgovoooogrobggbrvgrrgrobgorbrvoogrogooboobrrgobbrbgoorvbrogvbgrbbbbgbobgbbgovbvogorbbboobvvvooobrogvgovvboggrrvborobrbrgrrrrgrrggobgbobbggroorogoobrbbrbobbbbggrgorooggrgroorobbrgvrorbbbbovbrgrbroogoobobbboggvobrrobrovgvrbvgroorgbgogovrorbvvbobbbobvggrrborgbrvovvvgvorbobgboobbbbgoorboggrobrbrggvgrbvbgbvvrggobvoororobgbvrgbgbbooooobbooborrogggorovgbbobgbbvrggovogobboobgrrrbbgborbbrvgrbbvvvbgbrvooooororobobvgrovogvrvogoogbvoobrgrovboobrbgovboboboobgbvvoorbogbggbbvrovrgggovrbovogggovbggboobbbgggrobobgobbvoorborbooogvbvvgbgrogrrrbobggvvgoorrvrooobroboroorobgbogrgorbgvbgogogvboooobrrrrogrggrvrbovobogbvoboogovbbrobobbggv";
    char current = 'r';
    char next;
    unsigned sum = 0;
    for (unsigned i = 0; ; ++i)
    {
        next = program[i];

        if (next == '\0')
            break;

        sum += distanceToNext(current, next);
        current = next;
    }

    std::printf("result part1: %d\n", sum);
}

void part2()
{
    const char* preference = "rvbgyo";
    const char* program = "bbgorbobbobvbbrgrvrroovoovvgggooovbogboobvoogroorrvbgborgrorroogboobvoboroovrobbovgbovrborooroboorobgoorrbbvoobboogrrvbrgbvoboogbvbvrboroogovrgggrorgbooogboogrrovooovbbogvorbgobgrvggbogbvorvvgbbboborbbgovroogoogoorgoovgbgbvrorrorbovrogrgvrrooogoooggvoovovborgogroboorbbgggrooroorrorbgobrbrgbbogbrbogrrorgrvrroovvbbobgbogoorggborooooogbgvrbobbooovrgrbvrorgovbovbgbvggrogrrbgovvrgbovorvgbgovoooogrobggbrvgrrgrobgorbrvoogrogooboobrrgobbrbgoorvbrogvbgrbbbbgbobgbbgovbvogorbbboobvvvooobrogvgovvboggrrvborobrbrgrrrrgrrggobgbobbggroorogoobrbbrbobbbbggrgorooggrgroorobbrgvrorbbbbovbrgrbroogoobobbboggvobrrobrovgvrbvgroorgbgogovrorbvvbobbbobvggrrborgbrvovvvgvorbobgboobbbbgoorboggrobrbrggvgrbvbgbvvrggobvoororobgbvrgbgbbooooobbooborrogggorovgbbobgbbvrggovogobboobgrrrbbgborbbrvgrbbvvvbgbrvooooororobobvgrovogvrvogoogbvoobrgrovboobrbgovboboboobgbvvoorbogbggbbvrovrgggovrbovogggovbggboobbbgggrobobgobbvoorborbooogvbvvgbgrogrrrbobggvvgoorrvrooobroboroorobgbogrgorbgvbgogogvboooobrrrrogrggrvrbovobogbvoboogovbbrobobbggv";

    char current = 'r';
    unsigned sum = 0;

    for (unsigned preferredIdx = 0; preferredIdx < PERIOD; preferredIdx++)
    {
        char preferredChar = preference[preferredIdx];
        unsigned counter = 0;

        for (unsigned programIdx = 0; program[programIdx] != '\0'; programIdx++)
        {
            if (program[programIdx] == preferredChar)
                counter++;
        }

        if (counter == 0)
            continue;

        sum += distanceToNext(current, preferredChar) + (PERIOD * (counter - 1));
        current = preferredChar;
    }

    std::printf("result part2: %d\n", sum);
}

int main()
{
    positions['r'] = 0;
    positions['o'] = 1;
    positions['y'] = 2;
    positions['g'] = 3;
    positions['b'] = 4;
    positions['v'] = 5;

    part1();
    part2();
    return 0;
}
