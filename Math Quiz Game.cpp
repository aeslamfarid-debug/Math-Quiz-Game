```cpp
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

enum enLevels { Easy = 1, Med = 2, Hard = 3, Mix = 4 };
enum enOperation { Add = 1, Sub = 2, Mul = 3, Div = 4, MixType = 5 };

int RandomNumber(int From, int To)
{
	int RandNum = rand() % (To - From + 1) + From;
	return RandNum;
}

int CalculateNumbers(int num1, int num2, enOperation opType)
{
	switch (opType)
	{
	case enOperation::Add:
		return num1 + num2;
	case enOperation::Sub:
		return num1 - num2;
	case enOperation::Mul:
		return num1 * num2;
	case enOperation::Div:
		return num1 / num2;
	default:
		return num1 * num2;
	}
}

struct stQuestion
{
	int Num1 = 0;
	int Num2 = 0;
	enLevels LevelQuiz;
	enOperation Operation;
	int PlayerAnswer = 0;
	int CorrectAnswer = 0;
	bool answer = false;
};

struct stQuiz
{
	stQuestion Question[100];
	enLevels Levels;
	enOperation opType;
	int TotalRounds = 0;
	int RightAnswer = 0;
	int WrongAnswer = 0;
	bool isPass = false;
};

enOperation RandOpType(stQuestion Question)
{
	return enOperation(RandomNumber(1, 4));
}

stQuestion GenerateQuestion(enLevels Levels, enOperation Operation)
{
	stQuestion Question;
	if (Levels == enLevels::Mix)
	{
		Levels = enLevels(RandomNumber(1, 3));
	}
	if (Operation == enOperation::MixType)
	{
		Operation = RandOpType(Question);
	}
	Question.Operation = Operation;

	switch (Levels)
	{
	case enLevels::Easy:
		Question.Num1 = RandomNumber(1, 10);
		Question.Num2 = RandomNumber(1, 10);
		Question.CorrectAnswer = CalculateNumbers(Question.Num1, Question.Num2, Operation);
		Question.LevelQuiz = Levels;
		return Question;

	case enLevels::Med:
		Question.Num1 = RandomNumber(11, 50);
		Question.Num2 = RandomNumber(11, 50);
		Question.CorrectAnswer = CalculateNumbers(Question.Num1, Question.Num2, Operation);
		Question.LevelQuiz = Levels;
		return Question;

	case enLevels::Hard:
		Question.Num1 = RandomNumber(51, 100);
		Question.Num2 = RandomNumber(51, 100);
		Question.CorrectAnswer = CalculateNumbers(Question.Num1, Question.Num2, Operation);
		Question.LevelQuiz = Levels;
		return Question;
	}
}

short ReadRounds()
{
	int Rounds = 0;
	do
	{
		cout << "Enter the number of rounds you want to play:\n";
		cin >> Rounds;
	} while (Rounds <= 0);

	return Rounds;
}

int ReadAnswer()
{
	int Answer;
	cin >> Answer;
	return Answer;
}

enLevels ReadLevel()
{
	int read = 0;
	cout << "Enter Level [Easy = 1], [Med = 2], [Hard = 3], [Mix = 4]: ";
	cin >> read;
	return enLevels(read);
}

enOperation ReadOpType()
{
	int read = 0;
	cout << "Enter Operation Type [Add = 1], [Sub = 2], [Mul = 3], [Div = 4], [MixType = 5]: ";
	cin >> read;
	cout << endl;
	return enOperation(read);
}

string GetQuestionLevelText(enLevels Level)
{
	string arrQuestionLevelText[4] = { "Easy", "Medium", "Hard", "Mixed" };
	return arrQuestionLevelText[Level - 1];
}

char GetQuestionOpText(enOperation opType)
{
	char arrQuestionOperationText[5] = { '+', '-', '*', '/', 'M' };
	return arrQuestionOperationText[opType - 1];
}

void GenerateQuiz(stQuiz& quiz)
{
	for (int i = 0; i < quiz.TotalRounds; i++)
	{
		quiz.Question[i] = GenerateQuestion(quiz.Levels, quiz.opType);
	}
}

string GetOpTypeSymbol(enOperation OpType)
{
	switch (OpType)
	{
	case enOperation::Add:
		return "+";
	case enOperation::Sub:
		return "-";
	case enOperation::Mul:
		return "*";
	case enOperation::Div:
		return "/";
	default:
		return "Mix";
	}
}

void PrintQuestion(stQuiz& quiz, short num)
{
	cout << "Question [" << num + 1 << "/" << quiz.TotalRounds << "]" << "\n\n";
	cout << quiz.Question[num].Num1 << "\n" << quiz.Question[num].Num2 << " " << GetOpTypeSymbol(quiz.Question[num].Operation) << endl;
	cout << "----------------------\n";
}

void ScreenColors(stQuiz& quiz, short num)
{
	if (quiz.Question[num].answer)
		system("color 2F");
	else
		system("color 4F");
}

void PrintCorrectAnswer(stQuiz& quiz, short num)
{
	if (quiz.Question[num].PlayerAnswer != quiz.Question[num].CorrectAnswer)
	{
		quiz.Question[num].answer = false;
		cout << "Wrong Answer :-( \n";
		cout << "The Right Answer = " << quiz.Question[num].CorrectAnswer << endl;
		quiz.WrongAnswer++;
	}
	else
	{
		quiz.Question[num].answer = true;
		cout << "Right Answer :-) \n";
		quiz.RightAnswer++;
	}
	ScreenColors(quiz, num);
}

void PrintQuiz(stQuiz& quiz)
{
	for (short i = 0; i < quiz.TotalRounds; i++)
	{
		PrintQuestion(quiz, i);
		quiz.Question[i].PlayerAnswer = ReadAnswer();
		PrintCorrectAnswer(quiz, i);
	}
	quiz.isPass = (quiz.RightAnswer >= quiz.WrongAnswer);
}

string PassOrFail(bool isPass)
{
	if (isPass)
		return "Pass";
	else
		return "Fail";
}

void PrintFinalScore(stQuiz& quiz)
{
	cout << "\n";
	cout << "---------------------------------------\n";
	cout << "The Final Result is " << PassOrFail(quiz.isPass) << endl;
	cout << "---------------------------------------\n";
	cout << "Number of Questions: " << quiz.TotalRounds << endl;
	cout << "Questions Level: " << GetQuestionLevelText(quiz.Levels) << endl;
	cout << "Operation Type: " << GetQuestionOpText(quiz.opType) << endl;
	cout << "Right Answers: " << quiz.RightAnswer << endl;
	cout << "Wrong Answers: " << quiz.WrongAnswer << endl;
	cout << "---------------------------------------\n";
}

void PlayGame()
{
	stQuiz quiz;
	quiz.TotalRounds = ReadRounds();
	quiz.Levels = ReadLevel();
	quiz.opType = ReadOpType();
	GenerateQuiz(quiz);
	PrintQuiz(quiz);
	PrintFinalScore(quiz);
}

void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		system("cls");
		system("color 0F");
		PlayGame();
		cout << "Do you want to play again? Y/N?\n";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();
}

```