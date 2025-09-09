// Tiffany Redd
// CMP SCI 2250
// Project 4 - Stack

// This program takes a user's input of text and tests for proper use of delimiters.
// It will parse the user's input and return mismatched delimiters, right delimiters without a left delimiter,
// and left delimiters without a right delimiter.

#include<iostream>
#include<string>
#include<cctype>

using namespace std;

class DelimiterStack
{
	private:
		struct DelimiterNode
		{
			char character;
			int lineNumber;
			int charCount;
			struct DelimiterNode *nextnode;
		};
	// Define stack top
	DelimiterNode *top;

	public:
	//Constructor
	DelimiterStack()
	{
		top = nullptr;
	}
	//Destructor
	~DelimiterStack();
	//Stack Operations
	void push(char, int, int);
	void popDelimiter(char&, int &, int &); // reference variables because three variables cannot be returned through return statement
	bool isEmpty();
};
// Member function definitions
DelimiterStack::~DelimiterStack()
{
	DelimiterNode *ptrDemNode = nullptr, *ptrnextNode = nullptr;
	ptrDemNode = top;

	while (ptrDemNode != nullptr)
	{
		ptrnextNode = ptrDemNode->nextnode;
		delete ptrnextNode;
		ptrDemNode = ptrnextNode;
	}
}
void DelimiterStack::push(char numcharacter,int numline,int numcount)
{
	DelimiterNode *newNode = nullptr;
	newNode = new DelimiterNode;
	newNode->character = numcharacter;
	newNode->lineNumber = numline;
	newNode->charCount = numcount;
	// If there are no nodes in the list make newnode the first node.
	if(isEmpty())
	{
		top = newNode;
		newNode->nextnode = nullptr;
	}
	else // otherwise, insert newnode before top.
	{
		newNode->nextnode = top;
		top = newNode;
	}
}
void DelimiterStack::popDelimiter(char &numcharacter,int &numline,int &numcount)
{
	DelimiterNode *temp = nullptr;
	if(isEmpty())
	{
		numcharacter = ';';
		numline = -1;
		numcount = -1;
	}
	else
	{
		numcharacter = top->character;
		numline = top->lineNumber;
		numcount = top->charCount;
		temp = top->nextnode;
		delete top;
		top = temp;
	}
}
bool DelimiterStack::isEmpty()
{
	bool status;
	if (!top)
		status = true;
	else
		status = false;
	return status;
}

// Main function
int main()
{
	// variable declarations and initializations
	int countVar = 0;
	DelimiterStack mydelistack;
	// Push variables
	char charPush = '~';
	int linePush = -1;
	int countPush = -1;
	// Pop variables
	char charPop;
	int linePop;
	int countPop;
	bool popCheck = false;

	string currentLine = "";

	cout << "Please enter code block. Enter 'DONE' once finished." << endl;

	do
	{
		charPush = '~';
		linePush = -1;
		countPush = -1;
		countVar++;

		getline(cin,currentLine);
		// parse the input line ignore non delimiters
		for (float i = 0; i < currentLine.length(); i++)
		{
			// if an opening delimiter, push
			if(currentLine.at(i)=='{' || currentLine.at(i)=='(' || currentLine.at(i) =='[')
			{
				charPush = currentLine.at(i);
				linePush = i;
				countPush = countVar;
				mydelistack.push(charPush,linePush,countPush);
			}
			// if a closing delimiter, pop
			if(currentLine.at(i)=='}' || currentLine.at(i)==')' || currentLine.at(i) ==']')
			{
				mydelistack.popDelimiter(charPop,linePop,countPop);
				if(linePop != -1)
				{
					if (currentLine.at(i) == ']' && charPop =='[')
					{
						break;
					}
					else if (currentLine.at(i) == '}' && charPop =='{')
					{
						break;
					}
					else if (currentLine.at(i) == ')' && charPop =='(')
					{
						break;
					}
					else
					{
						cout << "Mismatched delimiter " << charPop << " found at line " << countPop << ", char " << linePop << " does not match " << currentLine.at(i) << " found at line " << countVar << ", char " << i + 1 << endl;
					}
				}
				// check if any error needs to be thrown
				else if (!popCheck && charPush =='~' && linePush == -1 && countPush == -1)
				{
					cout << "Right delimiter " << currentLine.at(i) << " had no left delimiter found at line " << countVar << ", char " << i + 1 << endl;
				}
			}
		}
		// rest of your logic
	}
	while (currentLine != "DONE");

	// rest of the logic
	bool endCheck = mydelistack.isEmpty();
	if (endCheck)
	{
		cout << "The block is properly delimited." << endl;
	}
	while (!endCheck)
	{
		mydelistack.popDelimiter(charPop, linePop, countPop);
		cout << "Left delimiter " << charPop << " at line " << countPop << ", char " << linePop << " had no right delimiter." << endl;
		endCheck = mydelistack.isEmpty();
	}
	return 0;
}
