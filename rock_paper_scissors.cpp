#include <iostream>
#include <cstdlib>

using namespace std;
// Tabs
string Tabs(short NumberOfTabs)
{
    string t = "";
    for (short i = 0; i < NumberOfTabs; i++)
    {
        t = t + "\t";
    }
    return t;
}

// Header
void Header()
{
    cout << Tabs(3) << "_________________________________________________________________\n";
    cout << Tabs(3) << "__________________+++ G a m e   O v e r e +++____________________\n";
    cout << Tabs(3) << "_________________________________________________________________\n";
}

// Footer
void Footer()
{
    cout << "\n";
    cout << Tabs(3) << "_________________________________________________________________\n";
}

// Reset Screen
void RestScreen()
{
    printf("\033]111\007");
}

// Get Number In Range
short ReadNumberInRange(short From, short To, string Message)
{
    short Number = 0;

    do
    {
        cout << Message;
        cin >> Number;

        while (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            cout << "Invalid Number! Please nter a valid one: ";
            cin >> Number;
        }
        
    } while (Number < From || Number > To);

    return Number;
}

// To Get Random Number
int RandomNumber(int From, int To)
{
    int RandomNumber = 0;
    RandomNumber = rand() % (To - From + 1) + From;

    return RandomNumber;
}

// Get How many rounds
short HowManyRounds()
{
    return ReadNumberInRange(1, 10, "\nHow Many Rounds (1 - 10) ?");
}

// Enum Choices
enum enGameChoice
{
    Rock = 1,
    Paper = 2,
    Scissors = 3
};

// Enum Winner
enum enWinner
{
    Player1 = 1,
    Computer = 2,
    Draw = 3
};

// Struct Round 
struct stRoundInfo
{
    short RoundNumber = 0;
    enGameChoice Player1Choice;
    enGameChoice ComputerChoice;
    enWinner Winner;
    string WinnerName = "";
};

// Struct Game
struct stGameResult
{
    short GameRounds = 0;
    short Player1WinTimes = 0;
    short ComputerWinTimes = 0;
    short DrawTimes = 0;
    enWinner Winner;
    string WinnerName = "";
};

// Computer Choice
enGameChoice ReadComputerChoice()
{
    return (enGameChoice)RandomNumber(1, 3);
}

// Player1 Choice
enGameChoice ReadPlayer1Choice()
{
    return (enGameChoice)ReadNumberInRange(1, 3, "\nYour choice: [1]: Rock, [2]: Paper, [3]: Scissors ? ");
}

// Round Winner
enWinner WhoWonTheRound(stRoundInfo Info)
{
    if (Info.Player1Choice == Info.ComputerChoice)
        return enWinner::Draw;

    switch (Info.Player1Choice)
    {
    case enGameChoice::Rock:
        return (Info.ComputerChoice == enGameChoice::Paper) ? enWinner::Computer : enWinner::Player1;
    case enGameChoice::Paper:
        return (Info.ComputerChoice == enGameChoice::Scissors) ? enWinner::Computer : enWinner::Player1;
    case enGameChoice::Scissors:
        return (Info.ComputerChoice == enGameChoice::Rock) ? enWinner::Computer : enWinner::Player1;
    }
    return enWinner::Draw;
}

// Game Winner
enWinner WhoWonTheGame(short Player1WinTimes, short ComputerWinTimes)
{
    if (Player1WinTimes > ComputerWinTimes)
        return enWinner::Player1;
    else if (Player1WinTimes < ComputerWinTimes)
        return enWinner::Computer;
    else
        return enWinner::Draw;
}

// Choice Name
string ChoiceName(enGameChoice Choice)
{
    string ArrChoiceNames[3] = {"Rock", "Paper", "Scissors"};
    return ArrChoiceNames[Choice - 1];
}

// Winner Name
string WinnerName(enWinner Winner)
{
    string ArrWinnerNames[3] = {"Player1", "Computer", "No Winner"};
    return ArrWinnerNames[Winner - 1];
}

// Print Round Results
void PrintRoundWinner(stRoundInfo RoundInfo)
{
    cout << "\n_________________ Round [" << RoundInfo.RoundNumber << "] _________________\n";
    cout << "\nPlayer1  Choice: " << ChoiceName(RoundInfo.Player1Choice) << "\n";
    cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << "\n";
    cout << "Round Winner  : [" << RoundInfo.WinnerName << "]\n";
    cout << "_____________________________________________\n";

    if (RoundInfo.Winner == enWinner::Draw)
    {
        printf("\033]11;#CAA701\007"); // #CAA701
    }
    else if (RoundInfo.Winner == enWinner::Player1)
    {
        printf("\033]11;#13AA09\007"); // #13AA09
    }
    else
    {
        printf("\033]11;#CD0C23\007"); // #CD0C23
    }

    cout << "\n";
}

// Print Game Result
void PrintGameResult(stGameResult GameResult)
{

    Header();

    cout << Tabs(3) << "Game Round         : " << GameResult.GameRounds << "\n";
    cout << Tabs(3) << "Player1 won times  : " << GameResult.Player1WinTimes << "\n";
    cout << Tabs(3) << "Computer won times : " << GameResult.ComputerWinTimes << "\n";
    cout << Tabs(3) << "Draw times         : " << GameResult.DrawTimes << "\n";
    

    if (GameResult.Player1WinTimes > GameResult.ComputerWinTimes)
    {
        cout << Tabs(3) << "Final Winner       : " << WinnerName(enWinner::Player1) << "\n";
        printf("\033]11;#13AA09\007"); // #13AA09
    }
    else if (GameResult.Player1WinTimes < GameResult.ComputerWinTimes)
    {
        cout << Tabs(3) << "Final Winner       : " << WinnerName(enWinner::Computer) << "\n";
        printf("\033]11;#CD0C23\007"); // #CD0C23
    }
    else
    {
        cout << Tabs(3) << "Final Winner       : " << WinnerName(enWinner::Draw) << "\n";
        printf("\033]11;#CAA701\007"); // #CAA701
    }

    Footer();
    cout << endl;
}

// Play Game
stGameResult PlayGame(short HowManyRounds)
{
    stRoundInfo RoundInfo;
    stGameResult GameResult;

    GameResult.Player1WinTimes = 0, GameResult.ComputerWinTimes = 0, GameResult.DrawTimes = 0;
    GameResult.GameRounds = HowManyRounds;

    for (short RoundNumber = 1; RoundNumber <= HowManyRounds; RoundNumber++)
    {
        RoundInfo.RoundNumber = RoundNumber;
        RoundInfo.Player1Choice = ReadPlayer1Choice();
        RoundInfo.ComputerChoice = ReadComputerChoice();
        RoundInfo.Winner = WhoWonTheRound(RoundInfo);
        RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);

        if (RoundInfo.Winner == enWinner::Player1)
            GameResult.Player1WinTimes++;
        else if (RoundInfo.Winner == enWinner::Computer)
            GameResult.ComputerWinTimes++;
        else
            GameResult.DrawTimes++;

        PrintRoundWinner(RoundInfo);
    }

    PrintGameResult(GameResult);

    return {HowManyRounds, GameResult.Player1WinTimes, 
        GameResult.ComputerWinTimes, GameResult.DrawTimes, 
        WhoWonTheGame(GameResult.Player1WinTimes, GameResult.ComputerWinTimes), 
        WinnerName(WhoWonTheGame(GameResult.Player1WinTimes, GameResult.ComputerWinTimes))};
}

// Start Game
void StartGame()
{
    char PlayAgain = 'Y';
    do
    {
        RestScreen();
        stGameResult GameResult = PlayGame(ReadNumberInRange(1, 3, "\nHow Many Rounds 1 to 10 ? "));

        cout << "\nDo you want to play again Y/N? ";
        cin >> PlayAgain;

    } while (PlayAgain == 'Y' || PlayAgain == 'y');
    
}

int main()
{
    srand((unsigned)time(NULL));

    StartGame();
    return 0;
}