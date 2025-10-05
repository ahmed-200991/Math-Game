#include <iostream>
#include <cstdlib>

using namespace std;

enum enQuestionLevel {Easy = 1, Med = 2, Hard = 3, Mix = 4};
enum enOpType {Add = 1, Sub = 2, Mul = 3, Div = 4, MixOp = 5};

struct stQuestion
{
    int Num1 = 0;
    int Num2 = 0;
    enOpType OpType;
    enQuestionLevel QuestionLevel;
    int PlayerAnswer = 0;
    int CorrectAnswer = 0;
    bool AnswerResult = false;
};

struct stQuizz
{
    stQuestion QuestionsList[100];
    short NumOfQuestions;
    enOpType OpType;
    enQuestionLevel QuestionLevel;
    short NumOfRightAnswer = 0;
    short NumOfWrongAnswer = 0;
    bool IsPass = false;
};

int RandomNumber(int From, int To)
{
    int randNum = rand() % (To - From + 1) + From;
    return randNum;
}

short ReadHowManyQuestions()
{
    short NumberOfQuestions;
    do
    {
        cout << "How Many Questions do you want to answer From [ 1 ] To [ 10 ] : ";
        cin >> NumberOfQuestions;
    } while (NumberOfQuestions < 1 || NumberOfQuestions > 10);
    return NumberOfQuestions;
}

enQuestionLevel ReadQuisLevel()
{
    short QuestionLevel = 0;
    do
    {
        cout << "Enter Question Level [ 1 ] Easy, [ 2 ] Medium, [ 3 ] Hard, [ 4 ] Mix : ";
        cin >> QuestionLevel;
    } while (QuestionLevel < 1 || QuestionLevel > 4);
    return (enQuestionLevel)QuestionLevel;
}

string GetQuestionLevelText(enQuestionLevel QuestionLevel)
{
    string arrQuestionLevelText[4] = { "Easy","Med","Hard","Mix" };
    return arrQuestionLevelText[QuestionLevel - 1];
}

enOpType ReadOpType()
{
    short OpType;
    do
    {
        cout << "Enter Operation Type [ 1 ] Add, [ 2 ] Sub, [ 3 ] Mul, [ 4 ] Div, [ 5 ] Mix : ";
        cin >> OpType;
    } while (OpType < 1 || OpType > 5);
    return (enOpType)OpType;
}

int SimpleCalculator(int Number1, int Number2, enOpType OpType)
{
    switch (OpType)
    {
    case enOpType::Add:
        return Number1 + Number2;
    case enOpType::Sub:
        return Number1 - Number2;
    case enOpType::Mul:
        return Number1 * Number2;
    case enOpType::Div:
        return Number1 / Number2;
    default:
        return Number1 + Number2;
    }
}

enOpType GetRandomOpType()
{
    int Op = RandomNumber(1, 4);
    return (enOpType)Op;
}

stQuestion GenerateQuestion(enQuestionLevel QuestionLevel, enOpType OpType)
{
    stQuestion Question;
    if (QuestionLevel == enQuestionLevel::Mix)
    {
        QuestionLevel = (enQuestionLevel)RandomNumber(1, 3);
    }
    
    if (OpType == enOpType::MixOp)
    {
        OpType = GetRandomOpType();
    }

    Question.OpType = OpType;

    switch (QuestionLevel)
    {
    case enQuestionLevel::Easy:
        Question.Num1 = RandomNumber(1, 10);
        Question.Num2 = RandomNumber(1, 10);

        Question.CorrectAnswer = SimpleCalculator(Question.Num1, Question.Num2, Question.OpType);
        Question.QuestionLevel = QuestionLevel;
        return Question;
    case enQuestionLevel::Med:
        Question.Num1 = RandomNumber(10, 50);
        Question.Num2 = RandomNumber(10, 50);

        Question.CorrectAnswer = SimpleCalculator(Question.Num1, Question.Num2, Question.OpType);
        Question.QuestionLevel = QuestionLevel;
        return Question;
    case enQuestionLevel::Hard:
        Question.Num1 = RandomNumber(50, 100);
        Question.Num2 = RandomNumber(50, 100);

        Question.CorrectAnswer = SimpleCalculator(Question.Num1, Question.Num2, Question.OpType);
        Question.QuestionLevel = QuestionLevel;
        return Question;
    }
    return Question;
}

void GenerateQuizQuestions(stQuizz& Quizz)
{
    for (int Question = 0; Question < Quizz.NumOfQuestions; Question++)
    {
        Quizz.QuestionsList[Question] = GenerateQuestion(Quizz.QuestionLevel, Quizz.OpType);
    }
}

int ReadQuestionAnswer()
{
    int Answer = 0;
    cin >> Answer;
    return Answer;
}

string GetSymboleOpType(enOpType OpType)
{
    switch (OpType)
    {
    case enOpType::Add:
        return "+";
    case enOpType::Sub:
        return "-";
    case enOpType::Div:
        return "/";
    case enOpType::Mul:
        return "*";
    default:
        return "Mix";
    }
}

string Tabs(short NumberOfTabs)
{
    string t = "";
    for (int i = 1; i < NumberOfTabs; i++)
    {
        t = t + "\t";
    }
    return t;
}

void PrintQuestion(int Question, stQuizz Quiz)
{
    cout << "\nQuestion [ " << Question + 1 << " / " << Quiz.NumOfQuestions << " ] >> " << endl;
    cout << Quiz.QuestionsList[Question].Num1 << endl;
    cout << Quiz.QuestionsList[Question].Num2 << "  " << GetSymboleOpType(Quiz.QuestionsList[Question].OpType) << endl;
    cout << "----------------" << endl;
}

void SetScreenColor(bool Right)
{
    if (Right)
        system("color 2F"); //turn screen to Green
    else
    {
        system("color 4F"); //turn screen to Red
        cout << "\a";
    }
}

void CorrectTheQuestionAnswer(stQuizz& Quiz, short QuestionNum)
{
    if (Quiz.QuestionsList[QuestionNum].PlayerAnswer != Quiz.QuestionsList[QuestionNum].CorrectAnswer)
    {
        Quiz.QuestionsList[QuestionNum].AnswerResult = false;
        Quiz.NumOfWrongAnswer++;
        cout << "Wrong Answer :-(" << endl;
        cout << "The Right Answer Is " << Quiz.QuestionsList[QuestionNum].CorrectAnswer << endl;
    }
    else
    {
        Quiz.QuestionsList[QuestionNum].AnswerResult = true;
        Quiz.NumOfRightAnswer++;
        cout << "Right Answer :-)" << endl;
    }

    SetScreenColor(Quiz.QuestionsList[QuestionNum].AnswerResult);
}

void AskAndCorrectQuestionListAnswers(stQuizz& Quiz)
{
    for (int Question = 0; Question < Quiz.NumOfQuestions; Question++)
    {
        PrintQuestion(Question, Quiz);
        Quiz.QuestionsList[Question].PlayerAnswer = ReadQuestionAnswer();
        CorrectTheQuestionAnswer(Quiz, Question);
    }

    Quiz.IsPass = (Quiz.NumOfRightAnswer >= Quiz.NumOfWrongAnswer);
}

string GetFinalResult(bool Result)
{
    if (Result)
        return "PASS :-)";
    else
        return "FAIL :-(";
}

void PrintQuizResults(stQuizz Quiz)
{
    cout << Tabs(3) << "--------------------------------------------\n";
    cout << Tabs(3) << "\t Final Result Is : " << GetFinalResult(Quiz.IsPass) << endl;
    cout << Tabs(3) << "--------------------------------------------\n";
    cout << Tabs(3) << "Number Of Questions     : " << Quiz.NumOfQuestions << endl;
    cout << Tabs(3) << "Questions Level         : " << GetQuestionLevelText(Quiz.QuestionLevel) << endl;
    cout << Tabs(3) << "Operation Type          : " << GetSymboleOpType(Quiz.OpType) << endl;
    cout << Tabs(3) << "Number Of Right Answers : " << Quiz.NumOfRightAnswer << endl;
    cout << Tabs(3) << "Number Of Wrong Answers : " << Quiz.NumOfWrongAnswer << endl;
    cout << Tabs(3) << "--------------------------------------------\n";
}

void ResetScreen()
{
    system("cls");
    system("color 0F");
}

void PlayMathGame()
{
    stQuizz Quiz;
    Quiz.NumOfQuestions = ReadHowManyQuestions();
    Quiz.QuestionLevel = ReadQuisLevel();
    Quiz.OpType = ReadOpType();

    GenerateQuizQuestions(Quiz);
    AskAndCorrectQuestionListAnswers(Quiz);

    PrintQuizResults(Quiz);
}

void StartGame()
{
    char YeOrNo;
    do
    {
        ResetScreen();
        PlayMathGame();
        cout << Tabs(4) << "Do You Want To Play Again [ Y ]:Yes,, [ N ]:No : ";
        cin >> YeOrNo;
    } while (YeOrNo == 'Y' || YeOrNo == 'y');
}

int main()
{
    srand((unsigned)time(NULL));
    StartGame();
    return 0;
}