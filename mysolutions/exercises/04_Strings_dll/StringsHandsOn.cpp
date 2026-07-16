#include "StringsHandsOn.h"								

StringsHandsOn::StringsHandsOn() : m_TxtNumber(LTBValType::LIMITINTEGER), m_TxtResult()
{
}

StringsHandsOn::~StringsHandsOn()																						
{
}

void StringsHandsOn::Initialize(GameSettings &gameSettings)
{
	gameSettings.SetWindowTitle(String("StringsHandsOn - Anonymous, Maarten - Engineering"));
	gameSettings.SetWindowWidth(842);
	gameSettings.SetWindowHeight(750);
	gameSettings.EnableConsole(false);
	gameSettings.EnableVSync(true);
	gameSettings.EnableAntiAliasing(false);
}

void StringsHandsOn::Start()
{
	m_TxtNumber.SetBounds(10, 685, 30, 30);
	m_TxtResult.SetBounds(60, 685, 60, 30);
	m_TxtResult.SetEnabled(false);

	m_TxtNumber.SetText(String("20"));
	m_TxtResult.SetText(String("60"));
}

void StringsHandsOn::End()
{
}

void StringsHandsOn::Tick(double deltaTime)
{
	if (m_TxtNumber.IsEntered())
	{
		String input = m_TxtNumber.GetText();
		int enteredNumber = input.ToInteger();
		int result = enteredNumber * 3;
		m_TxtResult.SetText(String(result));
	}
}

void StringsHandsOn::Draw(RECT rect)
{
	int x = 10, y = 10, dy = 20;

	// Test on default initialization of String objects
	String defaultString;
	GameEngine *const ge = GameEngine::GetSingleton();
	String dd("--");

	ge->DrawString(String("Test on default String"), x, y);
	ge->DrawString(dd + m_DefaultString + String("--"), x, y += dy);
	ge->DrawString(dd + defaultString + dd, x, y += dy);

	// How to initialize String objects
	y += dy;
	ge->DrawString(String("Initializing String objects"), x, y += dy);
	String quote2("Do not worry about your difficulties in Mathematics. I can assure youstd::mine are still greater.");
	String quote3 = String("The secret to creativity is knowing how to hide your sources.");
	ge->DrawString(dd + m_Quote1 + dd, x, y += dy);
	ge->DrawString(dd + quote2 + dd, x, y += dy);
	ge->DrawString(dd + quote3 + dd, x, y += dy);

	// How to declare, initialize and draw TCHAR variables
	y += dy;
	ge->DrawString(String("Declaring and initializing TCHAR variables"), x, y += dy);
	TCHAR numberChar = '1', letterChar = 'a', newLineChar = '\n', tabChar = '\t', e_aigu = '�';
	ge->DrawString(dd + String(numberChar) + 
		dd + String(letterChar) +
		dd + String (newLineChar) + 
		dd + String(tabChar) + 
		dd /*+ String(e_aigu) + dd*/, x, y += dy); 

	// Concatenate String objects using the + operator
	y += dy;
	String decimalDigits("1234567890"), alphabet("abcdefghijklmnopqrstuvwxyz");
	String concatenated = alphabet + decimalDigits;
	ge->DrawString(String("Both concatenated: ") + concatenated, x, y += dy);

	// At method to get a character from a String
	y += dy;
	TCHAR charAtIndex4 = decimalDigits.At(4);
	ge->DrawString(String("Content of decimalDigits: ") + decimalDigits, x, y += dy);
	ge->DrawString(String("The character at index 4: ") + String(charAtIndex4), x, y += dy);


	// At method to get the number of characters a String object contains
	y += dy;
	int lengthOfAlphabet = alphabet.Length();
	ge->DrawString(String("Content of alphabet: ") + alphabet, x, y += dy);
	ge->DrawString(String("Length of alphabet: ") + String(lengthOfAlphabet), x, y += dy);

	// Substr: to get part of a String
	y += dy;
	String first2digitsString = decimalDigits.SubStr(0, 2);
	String last2DigitsString = decimalDigits.SubStr(8);
	ge->DrawString(String("Getting the first 2 chars of the digits String: ") + first2digitsString, x, y += dy);
	ge->DrawString(String("Getting the last 2 chars of the digits String: ") + last2DigitsString, x, y += dy);

	// Using ToInteger to convert a number in String form into an integer
	y += dy;
	int first2digitsAsInt = first2digitsString.ToInteger();
	int last2DigitsAsInt = last2DigitsString.ToInteger();
	int sumOfIntegers = first2digitsAsInt + last2DigitsAsInt;
	ge->DrawString(String("Adding them after conversion to integer: ") + String(sumOfIntegers), x, y += dy);

	// Using ToDouble to convert a number in String form into a double
	double first2digitsAsDouble = first2digitsString.ToDouble();
	double last2digitsAsDouble = last2DigitsString.ToDouble();
	ge->DrawString(String("Adding them after conversion to double: ") + String(first2digitsAsDouble + last2digitsAsDouble), x, y += dy);

	// Using Find and Rfind to locate a String or character inside another String
	y += dy;
	String stringToSearch("abcd-abcd-abcd");
	String stringWithIndexes("01234567890123");
	ge->DrawString(stringToSearch, x, y += dy);
	ge->DrawString(stringWithIndexes, x, y += dy);

	int firstIndex = stringToSearch.Find('b');
	int lastIndex = stringToSearch.Rfind('b');
	ge->DrawString(String("First b :") + String(firstIndex), x, y += dy);
	ge->DrawString(String("Last b :") + String(lastIndex), x, y += dy);

	firstIndex = stringToSearch.Find(String("cd"));
	lastIndex = stringToSearch.Rfind(String("cd"));
	ge->DrawString(String("First cd :") + String(firstIndex), x, y += dy);
	ge->DrawString(String("Last cd :") + String(lastIndex), x, y += dy);

	int notFoundIndex = stringToSearch.Find(String("ed"));
	ge->DrawString(String("ed :") + String(notFoundIndex), x, y += dy);

}
