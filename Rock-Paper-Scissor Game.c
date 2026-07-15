
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum
{
    Rock = 1,
    Paper = 2,
    Scissor = 3

} enChoice;

typedef enum
{
    User,
    Computer,
    Draw

} enWinner;

typedef struct
{
    enChoice UserChoice;
    enChoice ComputerChoice;
    enWinner RoundWinner;

} stRoundResult;

typedef struct
{
    size_t Rounds;
    size_t UserWinTimes;
    size_t ComputerWinTimes;
    size_t DrawTimes;
    enWinner GameWinner;

} stGameresult;

int GetRandomNumber(short from, short to)
{
    return rand() % (to - from + 1) + from;
}

size_t ReadNumberOfRounds()
{
    size_t Rounds = 0;

    printf("How many rounds you want to play: ");
    while (scanf("%d", &Rounds) != 1 || Rounds <= 0)
    {
        while (getchar() != '\n')
            ;

        printf("\nInvalid number. Try again: ");
    }

    return Rounds;
}

enChoice ReadUserChoice()
{
    int Choice = 0;

    printf("\n\nchoose: [1]Rock  [2]Paper   [3]Scissor: ");

    while (scanf("%d", &Choice) != 1 || Choice < 1 || Choice > 3)
    {
        while (getchar() != '\n')
            ;

        printf("\nInvalid choice. Try again: ");
    }

    return (enChoice)Choice;
}

enChoice GetComputerChoice()
{
    return (enChoice)GetRandomNumber(1, 3);
}

enWinner WhoWonTheRound(enChoice UserChoice, enChoice ComputerChoice)
{
    if (UserChoice == ComputerChoice)
        return Draw;

    if ((UserChoice == Rock && ComputerChoice == Scissor) || (UserChoice == Paper && ComputerChoice == Rock) ||
        (UserChoice == Scissor && ComputerChoice == Paper))
    {
        return User;
    }

    return Computer;
}

enWinner WhoWonTheGame(int UserWinTimes, int ComputerWinTimes)
{

    if (UserWinTimes > ComputerWinTimes)
        return User;

    if (UserWinTimes < ComputerWinTimes)
        return Computer;

    return Draw;
}

const char *GetStringChoice(enChoice Choice)
{

    switch (Choice)
    {
    case Rock:
        return "Rock";

    case Paper:
        return "Paper";

    case Scissor:
        return "Scissor";
    }

    return "Unknown";
}

const char *GetWinnerName(enWinner Winner)
{

    switch (Winner)
    {
    case User:
        return "User";

    case Computer:
        return "Computer";

    case Draw:
        return "Draw";
    }

    return "Unknown";
}

void ColorSystem(enWinner winner)
{

    switch (winner)
    {

    case User:
        system("color 2F");
        break;

    case Computer:
        system("color 4F");
        printf("\a");
        break;

    case Draw:
        system("color 6F");
        break;
    }
}

void PrintRoundResult(int RoundNum, const stRoundResult *Round)
{
    printf("\n----------------Round Num %d Result-----------------", RoundNum);

    printf("\nUser Choice: %s", GetStringChoice(Round->UserChoice));
    printf("\nComputer Choice: %s", GetStringChoice(Round->ComputerChoice));
    printf("\nRound Winner: %s", GetWinnerName(Round->RoundWinner));

    printf("\n----------------------------------------------------------");

    ColorSystem(Round->RoundWinner);
}

void PrintGameResult(const stGameresult *GameResult)
{
    printf("\n\n\n------------------------ + + + + Game Over + + + + ------------------------");

    printf("\nRound(s): %d", GameResult->Rounds);
    printf("\nUser Win Times: %d", GameResult->UserWinTimes);
    printf("\nComputer Win Times: %d", GameResult->ComputerWinTimes);
    printf("\nDraw Times: %d", GameResult->DrawTimes);
    printf("\nGame Winner: %s", GetWinnerName(GameResult->GameWinner));

    printf("\n-----------------------------------------------------------------------------");

    ColorSystem(GameResult->GameWinner);
}

void StartGame(size_t Rounds)
{

    stRoundResult Roundinfo;
    stGameresult Gameinfo = {Rounds, 0, 0, 0, Draw};

    for (size_t i = 1; i <= Rounds; i++)
    {

        Roundinfo.UserChoice = ReadUserChoice();
        Roundinfo.ComputerChoice = GetComputerChoice();
        Roundinfo.RoundWinner = WhoWonTheRound(Roundinfo.UserChoice, Roundinfo.ComputerChoice);

        PrintRoundResult(i, &Roundinfo);

        if (Roundinfo.RoundWinner == User)
            Gameinfo.UserWinTimes++;
        else if (Roundinfo.RoundWinner == Computer)
            Gameinfo.ComputerWinTimes++;
        else
            Gameinfo.DrawTimes++;
    }

    Gameinfo.GameWinner = WhoWonTheGame(Gameinfo.UserWinTimes, Gameinfo.ComputerWinTimes);
    PrintGameResult(&Gameinfo);
}

int main()
{
    srand(time(NULL));

    char Answer = 'y';

    do
    {
        system("cls");
        system("color 0F");

        size_t Rounds = ReadNumberOfRounds();
        StartGame(Rounds);

        printf("\n\nDo you want to play again (Y/N): ");
        while (scanf(" %c", &Answer) != 1)
        {
            while (getchar() != '\n')
                ;

            printf("Invalid input, enter (Y/N): ");
        }

    } while (Answer == 'Y' || Answer == 'y');

    return 0;
}
