//-----------------------------------------------------------------
// Game Engine Object
// C++ Header - GameEngine.h - version v2_14 sept 2014 
// Copyright DAE Programming Team
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------

#pragma once

#include "ImprovedDaeEngine.h"
//-----------------------------------------------------------------
// Include Files
//-----------------------------------------------------------------
#pragma warning(disable: 4005)
// #define _WIN32_WINNT 0x0601 // Windows 7
#pragma warning(default: 4005)

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdlib.h>
#include <tchar.h>
#include <mmsystem.h>	// winmm.lib header, used for playing sound
#undef MessageBox

#include "AbstractGame.h" // needed to use abstract class as basis for all games
#include <vector>			// using std::vector for tab control logic
#include <queue>
#include <sstream>
#include "EngineResource.h"
#include "ResourceType.h"

// WindowsSDK
#include <dwrite.h>
#include <wincodec.h>
#include <d2d1.h>
#include <d2d1helper.h>

// Define M_PI and other constants
#define _USE_MATH_DEFINES 
#include "math.h"

//Unicode defs
#ifdef _UNICODE
#define tstring std::wstring
#define tstringstream std::wstringstream
#else
#define tstring std::string
#define tstringstream std::stringstream
#endif

// it is the version for programming 1 and programming 2, including the String class
// not yet implemented
// #define Prog12

#undef LoadImage

//-----------------------------------------------------------------
// Pragma Library includes
//-----------------------------------------------------------------
#pragma comment(lib, "msimg32.lib")		// used for transparency
#pragma comment(lib, "winmm.lib")		// used for sound
// libs used for Direct2D
#pragma comment(lib, "d2d1.lib")			
#pragma comment(lib, "WindowsCodecs.lib")	//WIC
#pragma comment(lib, "dwrite.lib")			//FONT

//-----------------------------------------------------------------
// GameEngine Forward Declarations
//-----------------------------------------------------------------
class Bitmap;
class String;
class StopWatch;
class Bitmap;
class Font;
class HitRegion;
class GUIBase;
class InputManager;

#define BLACK COLOR{0, 0, 0}
#define WHITE COLOR{255, 255, 255}

#define FULLYTRANSPARENT COLOR{0, 0, 0, 0}

#define RED COLOR{255, 0, 0}
#define GREEN COLOR{0, 255, 0}
#define BLUE COLOR{0, 0, 255}

#define YELLOW COLOR{255, 255, 0}
#define MAGENTA COLOR{255, 0, 255}
#define CYAN COLOR{0, 255, 255}

#define ORANGE COLOR{255, 127, 0}

//-----------------------------------------------------------------
// COLOR Struct
//-----------------------------------------------------------------
struct DAEDLL_API COLOR
{
	// -------------------------
	// Constructors 
	// -------------------------

	//
	// Default constructor fills the struct with color values 255, resulting in a white color 
	COLOR();

	//
	// Constructor: params are color values from 0 to 255
	// Example: COLOR myColor(255,0,127);
	COLOR(unsigned char redVal, unsigned char greenVal, unsigned char blueVal, unsigned char alphaVal = 255);

	// -------------------------
	// Datamembers 
	// -------------------------	
    unsigned char red, green, blue, alpha;
};

//-----------------------------------------------------------------
// RECT2 Struct
//-----------------------------------------------------------------
struct DAEDLL_API RECT2
{
	// -------------------------
	// Constructors 
	// -------------------------	
	//
	// Constructor: creates a RECT2 struct with 4 double values, used to hold floating point coordinates.
	// This default constructor sets these values to 0
	// Example: RECT2 myRECT2();
	RECT2();
	//
	// Constructor: creates a RECT2 struct with 4 double values, used to hold floating point coordinates.
	// Example: RECT2 myRECT2(1.5, 1.5, 254.2, 452.6);
	RECT2(double leftVal, double topVal, double rightVal, double bottomVal);
	
	// -------------------------
	// Datamembers 
	// -------------------------	
    double left, top, right, bottom;
};


//-----------------------------------------------------------------
// DOUBLE2 Struct
//-----------------------------------------------------------------
struct DAEDLL_API DOUBLE2
{
	// -------------------------
	// Friend declarations 
	// -------------------------
	friend std::ostream&		operator<<(std::ostream& os, DOUBLE2 right);					// Leftshift to a stream
	friend std::wostream&		operator<<(std::wostream& wos, DOUBLE2 right);					// Leftshift to a wide character stream
	friend DOUBLE2 DAEDLL_API	operator*(double factor, const DOUBLE2& right);					// Multiplication:										DOUBLE2 w = 2 * v;
	friend DOUBLE2 DAEDLL_API	Lerp(const DOUBLE2& from, const DOUBLE2& to, double lambda);	// Barycentric interpolation between two points:		DOUBLE2 r = Lerp(p,q,0.5)

	// -------------------------
	// Constructors 
	// -------------------------
	//
	// Default constructor gives the origin point
	DOUBLE2();	
	//
	// Usage: DOUBLE2 p(1,2);
	DOUBLE2(double x, double y);
	//
	// Internal use, not ment to be used by students
	// Construct from Direct2D
	DOUBLE2(const D2D1_POINT_2F& d2dPoint);	

	// -------------------------
	// Operators
	// -------------------------

	// Assignment:											DOUBLE2 r = a;
	DOUBLE2&		operator= (const DOUBLE2& other);			
	// Assignment from D2D								
	DOUBLE2&		operator= (const D2D1_POINT_2F& other);		
	// Vector addition:									
	// DOUBLE2 r = a + b;
	DOUBLE2			operator+ (const DOUBLE2& other) const;		
	// Vector subtraction:									
	// DOUBLE2 r = a - b;
	DOUBLE2			operator- (const DOUBLE2& other) const;		
	// Negation:											
	// DOUBLE2 w = -v;
	DOUBLE2			operator- () const;							
	// Identity:											
	// DOUBLE2 w = +v;
	DOUBLE2			operator+ () const;							
	// Right multiplication with a double:					
	// DOUBLE2 w = v * 2;
	DOUBLE2			operator* (double factor) const;			
	// Division by double:									
	// DOUBLE2 w = v/2;
	DOUBLE2			operator/ (double divisor) const;			
	// Translate this point inplace:						
	// p += v;
	DOUBLE2&		operator+=(const DOUBLE2& other);			
	// Translate this point inplace (opposite direction):	
	// p -= v;
	DOUBLE2&		operator-=(const DOUBLE2& other);			
	// Scale vector inplace:								
	// v *= s;
	DOUBLE2&		operator*=(double factor);					
	// Downscale vector inplace:							
	// v /= s;
	DOUBLE2&		operator/=(double divisor);					
	// Are two points exactly equal?						
	// p == q
	bool			operator==(const DOUBLE2& other) const;		
	// Are two points exactly unequal?						
	// p != q
	bool			operator!=(const DOUBLE2& other) const;		

	// -------------------------
	// Methods
	// -------------------------
	D2D1_POINT_2F	ToPoint2F() const;											// Convert to Direct2D
	bool			Equals(const DOUBLE2& other, double epsilon = 0.001) const;	// Are two points equal within a threshold?				p.Equals(q)
	String			ToString() const;											// Convert to String 
	double			DotProduct(const DOUBLE2& other) const;						// DotProduct:											double d = u.DotProduct(v);
	double			Determinant(const DOUBLE2& other) const;					// Determinant:											double d = u.Determinant(v);
	double			Norm() const;												// Norm of a vector:									double l = v.Norm();
	double			Length() const;												// Length of a vector:									double l = v.Length();
	double			AngleWith(const DOUBLE2& other) const;						// AngleWidth another vector:							double d = u.AngleWith(v);
	DOUBLE2			Normalized(double epsilon = 0.001) const;					// Normalized form of a vector:							DOUBLE2 u = v.Normalized();
	DOUBLE2			Orthogonal() const;											// Orthogonal:											DOUBLE2 w = v.Orthogonal();

	// -------------------------
	// Datamembers 
	// -------------------------
	double x, y;
};

//-----------------------------------------------------------------
// MATRIX3X2 Struct
//-----------------------------------------------------------------
struct DAEDLL_API MATRIX3X2
{
	// -------------------------
	// Friend declarations 
	// -------------------------
	friend MATRIX3X2 operator*(const MATRIX3X2& f1, const MATRIX3X2& f2); 			// Multiply or transform matrix f1 by matrix f2 (operator form)
	friend std::ostream& operator<<(std::ostream& os, const MATRIX3X2& right);		// Print to a stream.
	friend std::wostream& operator<<(std::wostream& wos, const MATRIX3X2& right);	// Print to a wstream.

	// -------------------------
	// Constructors 
	// -------------------------

	// Default constructor results in a unity matrix
	MATRIX3X2(DOUBLE2 dirX = DOUBLE2(1, 0), DOUBLE2 dirY = DOUBLE2(0, 1), DOUBLE2 orig = DOUBLE2(0, 0));	
	// Constructor, using doubles, all required
	MATRIX3X2(double e1X, double e1Y, double e2X, double e2Y, double oX, double oY);
	// Copy constructor
	MATRIX3X2(const MATRIX3X2& orig);
	// Construct from Direct2D, not for students
	MATRIX3X2(const D2D1::Matrix3x2F& mat);																		

	// -------------------------
	// Operators 
	// -------------------------
	
	// Are two matrices exactly equal?				p == q
	bool operator==(const MATRIX3X2& other) const;	
	// Are two matrices exactly unequal?			p != q
	bool operator!=(const MATRIX3X2& other) const;									

	// -------------------------
	// General Methods 
	// -------------------------
	// Transform a vector by this matrix, no translation			
	// DOUBLE2 w = b.Transform(v);
	DOUBLE2				TransformVector(DOUBLE2 v) const;
	// Transform a point by this matrix, including translation			
	// DOUBLE2 q = f.Transform(p);
	DOUBLE2				TransformPoint(DOUBLE2 p) const;	
	// Calculate the determinant
	double				Determinant() const;	
	// Calculate the inverse matrix
	MATRIX3X2			Inverse() const;
	// Are two matrices equal within a threshold?	p.Equals(q)
	bool				Equals(MATRIX3X2 p, double epsilon = 0.001) const;	
	// Creates a String containing a text representation of the values of the matrix
	String				ToString() const;			
	// Convert to Direct2D
	D2D1::Matrix3x2F	ToMatrix3x2F() const;										
	
	// Converts this matrix into a Identity matrix
	void SetAsIdentity();													
	// Converts this matrix into a Rotate matrix
	void SetAsRotate(double radians);										
	// Converts this matrix into a Translation matrix
	void SetAsTranslate(double tx, double ty);								
	// Converts this matrix into a Translation matrix
	void SetAsTranslate(DOUBLE2 pt);										
	// Converts this matrix into a Scale matrix
	void SetAsScale(double sx, double sy); 									
	// Converts this matrix into a Scale matrix
	void SetAsScale(double s);												

	// -------------------------
	// Static Methods 
	// -------------------------
	// Instantiate a rotation matrix: 
	// Matrix r = Matrix::Rotation(M_PI/2);
	static MATRIX3X2 CreateRotationMatrix(double radians);					
	// Instantiate an identity matrix: 
	// MATRIX3X2 m = MATRIX3X2::Identity();
	static MATRIX3X2 CreateIdentityMatrix();								
	// Instantiate a scale matrix: 
	// Matrix s = Matrix::Scaling(2);
	static MATRIX3X2 CreateScalingMatrix(double scale);						
	// Instantiate a scale matrix: 
	// Matrix s = Matrix::Scaling(2,-3);
	static MATRIX3X2 CreateScalingMatrix(double scaleX, double scaleY);		
	// Instantiate a scale matrix: 
	// Matrix s = Matrix::Scaling( DOUBLE2(2,-3) );
	static MATRIX3X2 CreateScalingMatrix(DOUBLE2 scaleXY);					
	// Instantiate a translation matrix: 
	// Matrix t = Matrix::Translation( Point2(2,3) );
	static MATRIX3X2 CreateTranslationMatrix(DOUBLE2 origin);				
	// Instantiate a translation matrix: 
	// Matrix t = Matrix::Translation(2,3);
	static MATRIX3X2 CreateTranslationMatrix(double tx, double ty);			


	// -------------------------
	// Datamembers
	// -------------------------
	DOUBLE2 dirX;	// The first matrix vector (the "x-axis")
	DOUBLE2 dirY;	// The second matrix vector (the "y-axis")
	DOUBLE2 orig; 	// The origin of  the coordinate matrix (the "translation")
};

//-----------------------------------------------------------------
// String Class
//-----------------------------------------------------------------

class DAEDLL_API String
{
public:
#ifdef _DEBUG
	static unsigned GetCounter();
	static void SetCounter(unsigned counter = 0);
#endif
	// -------------------------
	// Constructors & Destructor
	// -------------------------
	// Converts the first argument to a string 
	String(const String& sRef);
	String(String&& mRef);
	// Converts the first argument to a string 
	explicit String(const wchar_t* wideTextPtr = L"");
	// Converts the first argument to a string 
	explicit String(const char* singleTextPtr);
	// Converts the first argument to a string 
	explicit String(wchar_t character);
	// Converts the first argument to a string 
	explicit String(char character);
	// Converts the first argument to a string 
	explicit String(int number);
	// Converts the first argument to a string 
	explicit String(unsigned int number);
	// Converts the first argument to a string using precision digits 
	explicit String(double number, int precision = 2);

	virtual ~String();

	// -------------------------
	// General String Methods
	// -------------------------
	// Returns a TCHAR that is a copy of the character at position index in this String.
	TCHAR At(unsigned index) const;

	// Returns a newly constructed String object with its value initialized to a copy of a substring of this object.
	// The substring is the portion of the object that starts at character position index and spans until the end of the string).
	String SubStr(unsigned index) const;

	// Returns a newly constructed String object with its value initialized to a copy of a substring of this object.
	// The substring is the portion of the object that starts at character position index and spans length characters(or until the end of the string, whichever comes first).
	String SubStr(unsigned index, unsigned length) const;

	// Searches the String for the first occurrence of the character.
	int Find(TCHAR character) const;

	// Searches the String for the first occurrence of the argument.
	int Find(const String& sRef) const;

	// Searches the String for the last occurrence of the character.
	int Rfind(TCHAR character) const;

	// Searches the String for the last occurrence of the argument.
	int Rfind(const String& sRef) const;

	// Returns the length of the String, in terms of number of characters
	unsigned Length() const;

	// Compares the value of the String object to the value of the argument.
	bool Compare(const String& sRef) const;

	// Get the size of the string at it would be drawn on the screen, using the current font
	POINT DrawSize(Font *fnt = nullptr);

	// Trim this String
	void Trim();
	// -------------------------
	// Conversion Methods
	// -------------------------

	// Returns a pointer to an array that contains a null - terminated sequence of characters(i.e., a C - string) representing the current value of the String object.
	TCHAR* C_str() const;

	// Converts a string to a signed integer
	int ToInteger() const;

	// Converts a string to a double
	double ToDouble() const;

	// Converts a String to a lowercase String
	String ToLower() const;

	// ----------------------------------------
	// Overloaded operators: = , +=, +, and ==
	// ----------------------------------------

	// Assigns a new value to the String, replacing its current contents.
	String& operator=(const String &sRef);

	// Assigns a new value to the String, replacing its current contents.
	String& operator=(String &&mRef);

	// Extends the String by appending the argument at the end of its current value
	String& operator+=(const String &sRef);

	// Returns a String that is the concatenation of this String and the argument
	String operator+(const String &sRef) const;

	// Returns a String that is the concatenation of this String and the argument
	String operator+(const char *s) const;

	// Compares this string and the argument
	bool operator==(const String &sRef) const;

private:
	// -------------------------
	// Datamembers
	// -------------------------
	TCHAR* m_TextPtr;
	unsigned m_Length;
	void Allocate(unsigned nb);
};

//-----------------------------------------------------------------
// GameEngine Class
//-----------------------------------------------------------------
class DAEDLL_API GameEngine
{
private:
	// singleton implementation : private constructor + static pointer to game engine
	GameEngine();
	static GameEngine*  m_GameEnginePtr;

public:
	// Destructor
	virtual ~GameEngine();

	// Static methods
	static GameEngine* GetSingleton();

	// General Methods
	GameEngine *    SetGame(AbstractGame* gamePtr);
	int 			Run(HINSTANCE hInstance, int iCmdShow);
	bool			OpenWindow(int iCmdShow);
	LRESULT			HandleEvent(HWND hWindow, UINT msg, WPARAM wParam, LPARAM lParam);
	void			QuitGame(void);

	void			MessageBox(const String &text) const;

	// Input methods

	// Returns true when button is down and was down the previous frame
	// Example values for key are: VK_LEFT, 'A'. ONLY CAPITALS.
	bool IsKeyboardKeyDown(int key) const;
	// Returns true when button is down and was up the previous frame
	// Example values for key are: VK_LEFT, 'A'. ONLY CAPITALS.
	bool IsKeyboardKeyPressed(int key) const;
	// Returns true when button is up and was down the previous frame
	// Example values for key are: VK_LEFT, 'A'. ONLY CAPITALS.
	bool IsKeyboardKeyReleased(int key) const;

	// Returns true when button is down and was down the previous frame
	// Possible values for button are: VK_LBUTTON, VK_RBUTTON and VK_MBUTTON
	bool IsMouseButtonDown(int button) const;

	// Returns true when button is down and was up the previous frame
	// Possible values for button are: VK_LBUTTON, VK_RBUTTON and VK_MBUTTON
	bool IsMouseButtonPressed(int button) const;

	// Returns true when button is up and was down the previous frame
	// Possible values for button are: VK_LBUTTON, VK_RBUTTON and VK_MBUTTON
	bool IsMouseButtonReleased(int button) const;

	// Add GUI derived object to the GUI std::vector to be ticked automatically
	// NOT for students
	void RegisterGUI(GUIBase *guiPtr);

	// Remove GUI derived object from the GUI vector
	// NOT for students
	void UnRegisterGUI(GUIBase *guiPtr);

	void Resize(unsigned x, unsigned y);

	//Console Methods

	// ConsoleSetForeColor: Set the color of the text by blending the 3 basic colors to create 8 different color values
	//   -red:		enable(true) or disable(false) the red component
	//   -green:	enable(true) or disable(false) the green component
	//   -blue:		enable(true) or disable(false) the blue component
	//   -intensity: enable(true) or disable(false) highlight
	void ConsoleSetForeColor(bool red, bool green, bool blue, bool intensity);

	// ConsoleSetBackColor: Set the color of the background by blending the 3 basic colors to create 8 different color values
	//   -red: enable(true) or disable(false) the red component
	//   -green: enable(true) or disable(false) the green component
	//   -blue: enable(true) or disable(false) the blue component
	//   -intensity: enable(true) or disable(false) highlight
	void ConsoleSetBackColor(bool red, bool green, bool blue, bool intensity);

	// ConsoleClear: Remove all characters from the console and set the cursor to the top left corner
	void ConsoleClear() const;

	// ConsoleSetCursorPosition: Set the cursor on a specific column and row number
	void ConsoleSetCursorPosition(int column, int row);

	// ConsolePrintString: Display a String on the current cursor position. A new line is appended automatically
	void ConsolePrintString(const String& textRef);

	// ConsolePrintString: Display a std::string on the current cursor position. A new line is appended automatically
	//void ConsolePrintString(std::string text);

	// ConsolePrintString: Display a String on the position determined by column and row. A new line is appended automatically.
	//	-column: the column number 
	//	-row: the row number 
	void ConsolePrintString(const String& textRef, int column, int row);

	// ConsolePrintString: Display a std::string on the position determined by column and row. A new line is appended automatically.
	//	-column: the column number 
	//	-row: the row number 
	//void ConsolePrintString(std::string text, int column, int row);

	// Draw Methods		

	// Fills the client area of the window using the provided color, alpha is ignored 
	bool			DrawSolidBackground(COLOR backgroundColor);
	// Draws a line from p1 to p2 using the strokewidth
	bool			DrawLine(DOUBLE2 p1, DOUBLE2 p2, double strokeWidth = 1.0);
	// Draws a line from p1 to p2 using the strokewidth
	bool			DrawLine(POINT p1, POINT p2);
	// Draws a line from the coordinate defined by x1 and y1 to the coordinate define by x2 and y2
	bool			DrawLine(int x1, int y1, int x2, int y2);

	// Draws a polygon defined by the coordinates in ptsArr
	// count is the number of points that must be drawn
	// If close is true then it will connect the start and end coordinate
	bool			DrawPolygon(const std::vector<DOUBLE2>& ptsArr, unsigned  int count, bool close = true, double strokeWidth = 1.0);

	// Draws a polygon defined by the coordinates in ptsArr
	// count is the number of points that must be drawn
	// If close is true then it will connect the start and end coordinate
	bool			DrawPolygon(const std::vector<POINT>& ptsArr, unsigned  int count, bool close = true);

	// Fills the interior of a polygon defined by the coordinates in ptsArr
	// count is the number of points that must be drawn
	// If close is true then it will connect the start and end coordinate
	bool			FillPolygon(const std::vector<DOUBLE2>& ptsArr, unsigned  int count);

	// Fills the interior of a polygon defined by the coordinates in ptsArr
	// count is the number of points that must be drawn
	// If close is true then it will connect the start and end coordinate
	bool			FillPolygon(const std::vector<POINT>& ptsArr, unsigned  int count);

	// Draws a rectangle defined by a RECT2 struct
	bool			DrawRect(RECT2 rect, double strokeWidth = 1);
	// Draws a rectangle defined by two coordinates: topleft and rightbottom
	bool			DrawRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, double strokeWidth = 1.0);
	// Draws a rectangle defined by a RECT struct
	bool			DrawRect(RECT rect);
	// Draws a rectangle defined by 4 numbers representing the left side, top side, the right side and the bottom side
	bool			DrawRect(int left, int top, int right, int bottom);

	// Fills the interior of a rectangle defined by a RECT2 struct
	bool			FillRect(RECT2 rect);
	// Fills the interior of a rectangle defined by two coordinates: topleft and rightbottom
	bool			FillRect(DOUBLE2 topLeft, DOUBLE2 rightbottom);
	// Fills the interior of a rectangle defined by two coordinates: topleft and rightbottom
	bool			FillRect(POINT topLeft, POINT rightbottom);
	// Fills the interior of a rectangle defined by a RECT struct
	bool			FillRect(RECT rect);
	// Fills the interior of a rectangle defined by 4 numbers representing the left side, top side, the right side and the bottom side
	bool			FillRect(int left, int top, int right, int bottom);

	// Draws a rounded rectangle defined by a RECT2 struct,
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			DrawRoundedRect(RECT2 rect, int radiusX, int radiusY, double strokeWidth = 1.0);

	// Draws a rounded rectangle defined by two coordinates: topleft and rightbottom,
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			DrawRoundedRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, int radiusX, int radiusY, double strokeWidth = 1.0);

	// Draws a rounded rectangle defined by a RECT struct
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			DrawRoundedRect(RECT rect, int radiusX, int radiusY);

	// Draws a rounded rectangle defined by 4 numbers representing the left side, top side, the right side and the bottom side
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			DrawRoundedRect(int left, int top, int right, int bottom, int radiusX, int radiusY);

	// Fills the interior of a rounded rectangle defined by a RECT2 struct,
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			FillRoundedRect(RECT2 rect, int radiusX, int radiusY);

	// Fills the interior of a rounded rectangle defined by two coordinates: topleft and rightbottom,
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			FillRoundedRect(DOUBLE2 topLeft, DOUBLE2 rightbottom, int radiusX, int radiusY);

	// Fills the interior of a rounded rectangle defined by a RECT struct
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			FillRoundedRect(RECT rect, int radiusX, int radiusY);

	// Fills the interior of a rounded rectangle defined by 4 numbers representing the left side, top side, the right side and the bottom side
	//   the x-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	//   the y-radius for the quarter ellipse that is drawn to replace every corner of the rectangle.
	bool			FillRoundedRect(int left, int top, int right, int bottom, int radiusX, int radiusY);

	// Draws the outline of the specified ellipse using the specified position and radius
	// strokeWidth: The width of the stroke, in device-independent pixels. The value must be greater than or equal to 0.0f. 
	// If this parameter isn't specified, it defaults to 1.0f. The stroke is centered on the line.
	bool			DrawEllipse(DOUBLE2 centerPt, double radiusX, double radiusY, double strokeWidth = 1.0);

	// Draws the outline of the specified ellipse using the specified position and radius
	bool			DrawEllipse(int centerX, int centerY, int radiusX, int radiusY);

	// Paints the interior of the specified ellipse using the specified position and radius
	bool			FillEllipse(DOUBLE2 centerPt, double radiusX, double radiusY);

	// Paints the interior of the specified ellipse using the specified position and radius
	bool			FillEllipse(int centerX, int centerY, int radiusX, int radiusY);

	// Paints the interior of the specified ellipse using the specified position and radius
	bool			FillEllipse(POINT center, int radiusX, int radiusY);

	// Commented to prevent that this would compile: DrawString("blah", 10, 10);
	//bool			DrawString(std::string text, RECT boundingRect);
	//bool			DrawString(std::string text, RECT2 boundingRect);
	//bool			DrawString(std::string text, DOUBLE2 topLeft, double right = -1, double bottom = -1);
	//bool			DrawString(std::string text, int xPos, int yPos, int right = -1, int bottom = -1);

	// Draws text in the specified rectangle 
	bool			DrawString(const String& textRef, RECT boundingRect);

	// Draws text in the specified rectangle 
	bool			DrawString(const String& textRef, RECT2 boundingRect);

	// Draws text in the specified rectangle the topleft corner of the rectange is defined by the param topLeft
	// The params right and bottom are optional, if left out they are set to the max value of an float type 
	bool			DrawString(const String& textRef, DOUBLE2 topLeft, double right = -1, double bottom = -1);

	// Draws text in the specified rectangle; the topleft corner of the rectange is defined by the params xPos and yPos
	// The params right and bottom are optional, if left out they are set to the max value of an float type 
	bool			DrawString(const String& textRef, int xPos, int yPos, int right = -1, int bottom = -1);

	// Draws an image on the position
	// srcRect: defines the cliprect on the source image. Allows to draw a part of an image
	bool			DrawBitmap(Bitmap* imagePtr, DOUBLE2 position, RECT2 srcRect);

	// Draws an image on the position
	bool			DrawBitmap(Bitmap* imagePtr, DOUBLE2 position);

	// Draws an image on the position defined by x and y
	// srcRect: defines the cliprect on the source image. Allows to draw a part of an image
	bool			DrawBitmap(Bitmap* imagePtr, int x, int y, RECT srcRect);

	// Draws an image on the position defined by x and y
	bool			DrawBitmap(Bitmap* imagePtr, int x, int y);

	// Draws an image on position x:0, and y:0. Assuming that matrices are used to define the position.
	// srcRect: defines the cliprect on the source image. Allows to draw a part of an image
	bool			DrawBitmap(Bitmap* imagePtr, RECT srcRect);

	// Draws an image on position x:0, and y:0. Assuming that matrices are used to define the position.
	bool			DrawBitmap(Bitmap* imagePtr);

	// Draws the outline of a HitRegion in view space
	bool			DrawHitRegion(HitRegion* collisionMeshPtr);

	// Fills the interior of a HitRegion in view space
	bool			FillHitRegion(HitRegion* collisionMeshPtr);

	// Sets the matrix that defines world space
	void			SetWorldMatrix(const MATRIX3X2& mat);

	// Returns the matrix that defines world space
	MATRIX3X2		GetWorldMatrix();

	// Sets the matrix that defines view space
	void			SetViewMatrix(const MATRIX3X2& mat);

	// Returns the matrix that defines view space
	MATRIX3X2		GetViewMatrix();

	// Bitmaps are drawn using linear interpolation: slow, results in blurred pixels
	void			SetBitmapInterpolationModeLinear();

	// Bitmaps are drawn using nearest neighbour interpolation: fast,  results in big pixels
	void			SetBitmapInterpolationModeNearestNeighbor();

	// Set the font that is used to render text
	void			SetFont(Font* fontPtr);

	// Returns the font that is used to render text
	Font*			GetFont();

	// Set the built-in font asthe one to be used to render text 
	void			SetDefaultFont();

	// Sets the color of the brush that is used to draw and fill
	// Example: GAME_ENGINE->SetColor(COLOR(255,127,64));
	void			SetColor(COLOR colorVal);

	// Returns the color of the brush used to draw and fill
	// Example: COLOR c = GAME_ENGINE->GetColor();
	COLOR			GetColor();

	// Accessor Methods
	// Internal use only
	HINSTANCE				GetInstance() const;
	// Internal use only
	HWND					GetWindow() const;
	// Set a suffix to the default window title
	void					SetTitleSuffix(const String &suffix);
	// Internal use only
	String					GetTitle() const;
	// Internal use only
	WORD					GetIcon() const;
	// Internal use only
	WORD					GetSmallIcon() const;
	// Returns the width of the client area of the window
	int						GetWidth() const;
	// Returns the height of the client area of the window
	int						GetHeight() const;
	// Internal use only
	bool					GetSleep() const;
	// Internal use only
	ID2D1Factory*			GetD2DFactory() const;
	// Internal use only
	IWICImagingFactory*		GetWICImagingFactory() const;
	// Internal use only
	ID2D1HwndRenderTarget*	GetHwndRenderTarget() const;
	// Internal use only
	IDWriteFactory*			GetDWriteFactory() const;
	// Returns a POINT containing the window coordinates of the mouse
	// Usage example:
	// POINT mousePos = GAME_ENGINE->GetMousePosition();
	POINT					GetMousePosition() const;

	// Mutator Methods	

	// Internal use only
	void SetIcon(WORD wIcon);
	// Internal use only
	void SetSmallIcon(WORD wSmallIcon);
	// Internal use only
	void ApplyGameSettings(GameSettings &gameSettings);

	// Get info about drawed string 
	RECT GetStringMetrics(const String &str);

#ifdef _DEBUG
	InputManager *GetInputManager();
#endif

private:
	// Set when the game loses focus
	void SetSleep(bool bSleep);
	// Private Mutator Methods	
	void SetWindow(HWND hWindow);

	// If enable == true  --> then the game framerate is locked to the framerate of the attached display (60 fps)
	// If enable == false --> then the game framerate is free and depends on the rendertime. 
	void EnableVSync(bool bEnable = true);

	// ConsoleCreate: To be called from within in the GameInitialize method to prevent main window focus loss
	void ConsoleCreate();

	// True enable smooth drawing and filling of shapes
	void EnableAntiAlias(bool isEnabled);

	// Private Draw Methods
	bool CanIPaint() const;

	// Direct2D methods
	void Initialize();
	void D2DBeginPaint();
	bool D2DEndPaint();
	void CreateDeviceIndependentResources();
	void CreateD2DFactory();
	void CreateWICFactory();
	void CreateWriteFactory();
    void DiscardDeviceResources();
	void ExecuteDirect2DPaint();
	void GUITick(double deltaTime);
	void GUIPaint();
	void GUIConsumeEvents();

	// Member Variables
	HINSTANCE           m_hInstance;
	HWND                m_hWindow;
	String              m_Title;
	WORD                m_wIcon, m_wSmallIcon;
	int                 m_iWidth, m_iHeight;
	bool                m_bSleep;
	HANDLE				m_hKeybThread;
	DWORD				m_dKeybThreadID;
	AbstractGame*		m_GamePtr;
	HANDLE				m_ConsoleHandle;
	// Draw assistance variables
	bool				m_bPaintingAllowed;
	bool				m_bVSync;
			
	// Direct2D
	bool							m_bInitialized;
	ID2D1Factory*					m_D2DFactoryPtr;
    IWICImagingFactory*				m_WICFactoryPtr;
	ID2D1HwndRenderTarget*			m_RenderTargetPtr;
	IDWriteFactory*					m_DWriteFactoryPtr;
	StopWatch*						m_GameTickTimerPtr;
	
	// Direct2D Paint variables
    ID2D1SolidColorBrush*			m_ColorBrushPtr;
	D2D1_ANTIALIAS_MODE				m_AntialiasMode;
	MATRIX3X2						m_MatWorld, m_MatView;
	D2D1_BITMAP_INTERPOLATION_MODE	m_BitmapInterpolationMode;	// used when painting scaled bitmaps:
	Font*							m_DefaultFontPtr;			// Default Font --> deleted in destructor
	Font*							m_UserFontPtr;				// the pointer the user defines using SetFont() --> NOT deleted in destructor

	// GUI array
	std::vector<GUIBase*> *m_GUIPtrArr;

	// Input manager
	InputManager* m_InputPtr;

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, the declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	GameEngine(const GameEngine& geRef) = delete;
	GameEngine& operator=(const GameEngine& geRef) = delete;
private:
#ifdef _DEBUG
public:
#endif
	// SetTitle automatically sets the window class name to the same name as the title - easier for students 
	void SetTitle(const String& titleRef);
	void CreateDeviceResources();
	void SetWidth(int iWidth);
	void SetHeight(int iHeight);
	// Private Mutator Methods	
	void SetInstance(HINSTANCE hInstance);
	bool			RegisterWindowClass();
};

//-----------------------------------------------------
// GUIBase Class									
//-----------------------------------------------------

class DAEDLL_API GUIBase
{
	friend class GameEngine; //hide ConsumeEvent
public:
	GUIBase();							// Default Constructor
	GUIBase(const String& textRef);				// Constructor
	//GUIBase(const std::string& textRef);		// Constructor
	virtual ~GUIBase();					// Destructor

	//-------------------------------------------------
	// Methods - Member functions							
	//-------------------------------------------------

	// Replaces the current GUI text by the String text. 
	// Example: myGuiPtr->SetText(String("new Text"));
	virtual void SetText(const String& textRef);
	// Returns a copy of the text that is currently in the GUI
	// Example: String str = myGUIPtr->GetText();
	virtual String GetText() const;
	// Defines the position, width and height of the GUI  
	virtual void SetBounds(int left, int top, int width, int height);
	// Sets the font that wil be used for this GUI
	// Example: myGUIPtr->SetFont(String("Consolas"),24);
	void SetFont(const String& typeRef, int height);

	virtual void Paint() = 0;
	virtual void Tick(double deltaTime) = 0;
	virtual void HandleKeyInput(TCHAR character){};
	
	// enable/disable the textbox 
	// Example: myGUIPtr->SetEnabled(false);
	void SetEnabled(bool bEnable);
	
	// Sets the color of the background of the GUI
	// Example: myGUIPtr->SetBackColor(COLOR(255,0,124));
	void SetBackColor(COLOR backColor);
	
	// Sets the color of the foreground (text) of the GUI
	// Example: myGUIPtr->SetForeColor(COLOR(255,255,10));
	void SetForeColor(COLOR foreColor);

	// Sets the back color back default
	void SetDefaultBackColor();

	// Sets the fore color back default
	void SetDefaultForeColor();

protected:
	virtual void ConsumeEvent() = 0;
	bool PointInRect(RECT r, POINT pt) const;
	bool PointInRect(RECT r, DOUBLE2 pt) const;
	void LimitTextLengthToClientArea();
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------

	// dimension of bounding box of GUI
	RECT m_BoundingRect;

	// used to fit text in  box
	RECT m_ClientRect;

	String m_Text;
	Font *m_FontPtr;
	bool m_bTriggered;
	// True if the textbox is working as expected, false if disbled
	bool m_bEnabled;
	COLOR m_ForeColor, m_BackColor;
	COLOR m_DefaultForeColor, m_DefaultBackColor;

private:

	// initializes members for all constructors 
	void Initialize();

	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	GUIBase(const GUIBase& yRef);
	GUIBase& operator=(const GUIBase& yRef);
};

//-----------------------------------------------------------------
// TextBox Class
//-----------------------------------------------------------------
class DAEDLL_API TextBox : public GUIBase
{
public:
	TextBox(const TextBox& yRef) = delete;
	TextBox& operator=(const TextBox& yRef) = delete;
	// Default Constructor: No text will appear in the TextBox
	TextBox();						
	// Constructor: Example: m_TxtPtr = new TextBox(String("Some Text"));
	TextBox(const String& textRef);	// Constructor
	// Constructor: Example: m_TxtPtr = new TextBox(string("Some Text"));
	//TextBox(const std::string& text);	// Constructor
	// Destructor
	virtual ~TextBox();				

	//-------------------------------------------------
	// Methods - Member functions							
	//-------------------------------------------------
	// Internal use only
	virtual void Paint();
	// Internal use only
	virtual void Tick(double deltaTime);
	// Internal use only
	virtual void HandleKeyInput(TCHAR character);
	// returns true if the the enter key was pressed while the textbox was active
	bool IsEntered() const;
	// overridden, client area is smaller
	virtual void SetBounds(int left, int top, int width, int height);
protected:
	// Internal use only
	virtual void ConsumeEvent();
	// Has focus
	bool m_bArmed;

private:
	// Internal use only
	void DrawCaret();

	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	// Frequency at wich the caret blinks
	double m_BlinkFrequency;
	// Used for blinking
	double m_AccumulatedTime;
	// caret blinks: draw or not? 
	bool m_bCaretBlinkState;
	// Client area inset: how many pixels from the bounds to the characters
	const int m_ClientInset = 2;
};

//-----------------------------------------------------------------
// Button Class
//-----------------------------------------------------------------
class DAEDLL_API Button : public GUIBase
{
public:
	// Default Constructor: no text will appear on the Button
	Button();				
	// Constructor: Example: m_BtnPtr = new Button(String("Some Text"));
	Button(const String& textRef);	// Constructor
	// Constructor: Example: m_BtnPtr = new Button(string("Some Text"));
	//Button(const std::string& text);	// Constructor
	virtual ~Button();		// Destructor

	//-------------------------------------------------
	// Methods - Member functions							
	//-------------------------------------------------

	// Internal use only
	virtual void Paint();
	// Internal use only
	virtual void Tick(double deltaTime);
	// returns true if the button is pressed
	bool IsPressed() const;
	// Name of the bitmap to be showed when the button is pressed
	void SetPressedBitmap(const String& filenameRef);
	// Name of the bitmap to be showed when the button is not pressed
	void SetReleasedBitmap(const String& filenameRef);
	// Name of the bitmap to be showed when the button is pressed
	void SetPressedBitmap(HINSTANCE hInstance, unsigned res);
	// Name of the bitmap to be showed when the button is not pressed
	void SetReleasedBitmap(HINSTANCE hInstance, unsigned res);
	// if true, the bitmaps will be used to visualize the button
	void SetImageMode(bool bImageMode);

protected:
	// Internal use only
	virtual void ConsumeEvent();

private:
	// Internal use only
	void DrawClassicButton();
	void DrawImageButton();	
	
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	bool m_bArmed, m_bImageMode;
	Bitmap* m_BmpReleasedPtr, *m_BmpPressedPtr;
	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	Button(const Button& yRef);
	Button& operator=(const Button& yRef);
};

//-----------------------------------------------------------------
// Audio Class
//-----------------------------------------------------------------
class DAEDLL_API Audio// : public Caller
{
public:
	// -------------------------
	// Constructors & Destructor
	// -------------------------
	Audio(const String& nameRef);
	Audio(int IDAudio, const String& typeRef);

	virtual ~Audio();
	
	// -------------------------
	// General Methods
	// -------------------------
	const String&  GetName() const;
	const String&  GetAlias() const;
	int		GetDuration() const;
	bool	IsPlaying() const;
	bool	IsPaused() const;
	void	SwitchPlayingOff();				// internal use only, don't use this unless you know what you're doing
	void	SetRepeat(bool repeat);
	bool	GetRepeat() const;
	bool	Exists() const;
	int		GetVolume() const;
	int		GetType() const;

	// these methods are called to instruct the object. The methods that perform the actual sendstrings are private.
	void	Play(int msecStart = 0, int msecStop = -1);
	void	Pause();
	void	Stop();
	void	SetVolume(int volume);

	// commands are queued and sent through a Tick() which should be called by the main thread (mcisendstring isn't thread safe) 
	// has the additional benefit of creating a delay between mcisendstring commands
	void	Tick();

private:	
	// -------------------------
	// Member functions
	// -------------------------	
	void Create(const String& nameRef);
	void Extract(WORD id, const String& sTypeRef, const String& sFilenameRef);

	// private mcisendstring command methods and command queue datamember
	std::queue<String> *m_CommandQueue;
	void QueuePlayCommand(int msecStart);
	void QueuePlayCommand(int msecStart, int msecStop);
	void QueuePauseCommand();
	void QueueResumeCommand();
	void QueueStopCommand();
	void QueueVolumeCommand(int volume);		
	void QueuePositionCommand(int x, int y);
	void QueueCommand(const String& commandRef);
	void SendMCICommand(const String& commandRef) const;
			
	// -------------------------
	// Datamembers
	// -------------------------
	static int	m_Nr;
	String		m_FileName;
	String		m_Alias;
	bool		m_Playing, m_Paused;
	bool		m_MustRepeat;
	HWND		m_hWnd;
	int			m_Duration;
	int			m_Volume;
	
	// -------------------------
	// Handler functions
	// -------------------------	
	static LRESULT AudioProcStatic(HWND hWindow, UINT msg, WPARAM wParam, LPARAM lParam);

	// -------------------------
	// Disabling default constructor, default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	Audio();
	Audio(const Audio& aRef);
	Audio& operator=(const Audio& aRef);
};

//-----------------------------------------------------------------
// Extra OutputDebugString functions
//-----------------------------------------------------------------
void DAEDLL_API OutputDebugString(const String& textRef);

//-----------------------------------------------------------------
// Windows Procedure Declarations
//-----------------------------------------------------------------
LRESULT CALLBACK	WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);


//=======================================================================================
// StopWatch.h by Frank Luna (C) 2008 All Rights Reserved.
// Adapted for DAE by Bart Uyttenhove
//=======================================================================================
class DAEDLL_API StopWatch
{
public:
	// -------------------------
	// Constructors & Destructor
	// -------------------------
	StopWatch();
	virtual ~StopWatch();
	
	// -------------------------
	// General Methods
	// -------------------------

	// Returns the total time elapsed since reset() was called, NOT counting any
	// time when the clock is stopped.	
	double GetGameTime() const;  // in seconds

	// Returns the elapsed time since Tick was called
	double GetDeltaTime() const; // in seconds

	// Resets all 
	void Reset(); // Call before message loop.
	// Stores the start time
	void Start(); // Call when unpaused.
	// Stores the current time
	void Stop();  // Call when paused.
	// Calculates the time difference between this frame and the previous.
	// Use GetDeltaTime to retrieve that time
	void Tick();  // Call every frame.
	// Returns the state
	bool IsStopped() const;

private:
	//---------------------------
	// Private methods
	//---------------------------
	double m_SecondsPerCount;
	double m_DeltaTime;
	
	//---------------------------
	// Datamembers
	//---------------------------
	__int64 m_BaseTime;
	__int64 m_PausedTime;
	__int64 m_StopTime;
	__int64 m_PrevTime;
	__int64 m_CurrTime;

	bool m_bStopped;
	
	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	StopWatch(const StopWatch& sRef);
	StopWatch& operator=(const StopWatch& sRef);
};

class DAEDLL_API Bitmap
{
public:
	// -------------------------
	// Constructors & Destructor
	// -------------------------
	Bitmap(const String& fileNameRef);							// Load an Bitmap using a filename
	Bitmap(HINSTANCE hInstance, int resourceID);				// Load an Bitmap using a resourceID
	Bitmap(const resource_t &res);								// Load an Bitmap using a resourceID

	virtual ~Bitmap();			

	//-------------------------------------------------
	// Methods							
	//-------------------------------------------------
	// Internal use only. Do not use this method unless you realy know what you are doing
	ID2D1Bitmap*	GetBitmapPtr() const;

	// Returns the width of this image
	int	GetWidth() const;

	// Returns the height of this image
	int	GetHeight() const;

	// Returns the opacity of this image
	double GetOpacity() const;

	//The opacity level of an image has a range from 0 to 1
	//The GameEngine uses the opacity level to blend the image with the background
	void SetOpacity(double opacity);

	// Scans all pixels and turns the pixels with the given color transparent.
	// Carefull!! this is a very expensive operation. Use it in the GameStart only.
	// alpha is ignored
	void SetTransparencyColor(COLOR transparentColor);
private:
	//---------------------------
	// Private methods
	//---------------------------
	// Not intended to be used by students
	HRESULT LoadResourceBitmap(ID2D1RenderTarget* renderTargetPtr, IWICImagingFactory* wICFactoryPtr, HINSTANCE hInstance, unsigned int resourceNumber, const String& resourceTypeRef);
	// Not intended to be used by students
	HRESULT LoadResourceBitmap(IWICImagingFactory* wICFactoryPtr, const resource_t &resource);
	// Not intended to be used by students
	HRESULT LoadBitmapFromFile(ID2D1RenderTarget* renderTargetPtr, IWICImagingFactory* wICFactoryPtr, const String& uriRef, UINT destinationWidth, UINT destinationHeight);

	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	ID2D1Bitmap*			m_BitmapPtr;
	IWICFormatConverter*	m_ConvertorPtr;
	double					m_Opacity;//range: between 0 and 1
	String					m_FileName;
	int						m_ResourceID;

	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	Bitmap(const Bitmap& yRef);
	Bitmap& operator=(const Bitmap& yRef);	
};


class DAEDLL_API Font
{
public:
	// -------------------------
	// Constructors & Destructor
	// -------------------------

	// Provide a String containing a type name, 
	// and a number representing the desired size of the font
	// Example m_MyFont = new Font(String("Consolas"), 96);
	Font(const String& fontNameRef, float size);
	Font(IDWriteFactory *factory, const String& fontNameRef, float size);

	// Not intended to be used by students
	Font(IDWriteTextFormat *textFormatPtr);

	virtual ~Font();
	
	//-------------------------------------------------
	// Methods							
	//-------------------------------------------------
	// Not intended to be used by students
	IDWriteTextFormat*	GetTextFormat() const;

	//Horizontal left align 
	void	SetAlignHLeft();

	//Horizontal center align 
	void	SetAlignHCenter();

	//Horizontal right align 
	void	SetAlignHRight();

	// Vertical top align
	void	SetAlignVTop();

	// Vertical center align
	void	SetAlignVCenter();

	// Vertical bottom allign
	void	SetAlignVBottom();

private:
	///---------------------------
	/// Private methods
	///---------------------------
	// Not intended to be used by students
	void LoadTextFormat(IDWriteFactory *factory, const wchar_t* fontName, float size);

	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	IDWriteTextFormat* m_TextFormatPtr;
	
	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	Font(const Font& yRef);									
	Font& operator=(const Font& yRef);	
};


struct DAEDLL_API HIT
{
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	HIT():lambda(0){}
    double	lambda;
    DOUBLE2 point;
    DOUBLE2 normal;
};

extern bool IntersectLines(const DOUBLE2 &p1, const DOUBLE2 &p2, const DOUBLE2 &q1, const DOUBLE2 &q2, double& outLambda1, double& outLambda2, double epsilon = 1e-6);

struct DAEDLL_API CUBIC
{
	// -------------------------
	// Constructors 
	// -------------------------
	CUBIC();
	CUBIC(DOUBLE2 p0Param, DOUBLE2 p1Param, DOUBLE2 p2Param, DOUBLE2 p3Param);
		
	// -------------------------
	// Friend declarations 
	// -------------------------

	//-------------------------------------------------
	// Methods							
	//-------------------------------------------------
	bool IntersectLineSegments(const DOUBLE2 &p1, const DOUBLE2 &p2, const DOUBLE2 &q1, const DOUBLE2 &q2, double& outLambda1, double& outLambda2, double epsilon = 1e-6);
	void Split(CUBIC& c0, CUBIC& c1);
	void FitQuads(double squareTolerance, std::vector<DOUBLE2>& qs, int recurse=3, bool split=true);

	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
	DOUBLE2 p0, p1, p2, p3;
};


class SimplifiedGeometrySink : public ID2D1SimplifiedGeometrySink
{
public:
	// -------------------------
	// Constructor and Destructor
	// -------------------------
	SimplifiedGeometrySink(ID2D1GeometrySink* baseSink, double flatteningTolerance, std::vector<DOUBLE2>& lines, std::vector<DOUBLE2>& quads);
	virtual ~SimplifiedGeometrySink();
	
	//-------------------------------------------------
	// Methods							
	//-------------------------------------------------
    HRESULT STDMETHODCALLTYPE		QueryInterface(REFIID riid, void** ppvObject);
    virtual	ULONG STDMETHODCALLTYPE AddRef();
    virtual ULONG STDMETHODCALLTYPE Release();
    void STDMETHODCALLTYPE			SetFillMode(D2D1_FILL_MODE fillMode);
    void STDMETHODCALLTYPE			SetSegmentFlags(D2D1_PATH_SEGMENT vertexFlags);
    void STDMETHODCALLTYPE			BeginFigure(D2D1_POINT_2F startPoint, D2D1_FIGURE_BEGIN figureBegin);
    void STDMETHODCALLTYPE			AddLines(CONST D2D1_POINT_2F *points, UINT pointsCount);
    void STDMETHODCALLTYPE			AddBeziers(CONST D2D1_BEZIER_SEGMENT *beziers, UINT beziersCount);
    void STDMETHODCALLTYPE			EndFigure(D2D1_FIGURE_END figureEnd);
    HRESULT STDMETHODCALLTYPE		Close();
	
private:
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
    ID2D1GeometrySink*		m_BaseSink;
    std::vector<DOUBLE2>&	m_Lines;
    std::vector<DOUBLE2>&	m_Quads;
    double					m_FlatteningTolerance;
    DOUBLE2					m_Cursor;
	DOUBLE2					m_StartPoint; //Bart: used to close the figure

    // -------------------------
    // Disabling default copy constructor and default assignment operator.
    // If you get a linker error from one of these functions, your class is internally trying to use them. This is
    // an error in your class, these declarations are deliberately made without implementation because they should never be used.
    // -------------------------
    SimplifiedGeometrySink(const SimplifiedGeometrySink& sRef);				
    SimplifiedGeometrySink& operator=(const SimplifiedGeometrySink& sRef);	
};


class HitOutline
{
public:
    // Converts geometry to an outline suitable for ray casting.
    // maxDegree=1 => outline only contains line segments
    // maxDegree=2 => outline contains line segments and quadratic curve segments
    HitOutline(ID2D1Geometry* geometryPtr, ID2D1GeometrySink* targetSink, int maxDegree = 2, double flatteningTolerance = 1);
    virtual ~HitOutline();

    // Intersects this outline with a ray.
    // All points on the ray are p + lambda*v, where lambda >= 0
    // Returns all hits with lambda >= 0 && lambda < maxLambda.
    // Return number of hits.
    // Ignores hits facing in the same direction as v,
    // i.e. with dot(normal, v) * sense > 0
    int Raycast(DOUBLE2 p, DOUBLE2 v, double maxLambda, HIT* hitArr, int hitArrSize, double sense=-1);
	int SolveQuadratic(double a, double b, double c, double* xArr);
	double SolveLinear(double a, double b);

	static double DBL_NAN;
	static const int MAX_HITS = 100;

private:
	//-------------------------------------------------
	// Datamembers								
	//-------------------------------------------------
    std::vector<DOUBLE2> m_Lines;
    std::vector<DOUBLE2> m_Quads;
	HIT m_HitArr[MAX_HITS];

    // -------------------------
    // Disabling default copy constructor and default assignment operator.
    // If you get a linker error from one of these functions, your class is internally trying to use them. This is
    // an error in your class, these declarations are deliberately made without implementation because they should never be used.
    // -------------------------
    HitOutline(const HitOutline& hrRef);				
    HitOutline& operator=(const HitOutline& hrRef);	

};


//-----------------------------------------------------
// HitRegion Class									
//-----------------------------------------------------
class HitRegion
{
public: 

	//to be used as sense parameter of the RayCast function
	enum class IntersectionMode
	{
		INOUT, INGOING, OUTGOING
	};

	//---------------------------
	// Constructor(s)
	//---------------------------

	// Creates a rectangular hit volume
	// Example:
	// RECT r = {10, 10, 50, 50};
	// m_MyHitRegionPtr = new HitRegion(r);
	HitRegion(RECT rectangularHitVolume);	

	// Creates an elliptical hit volume
	// Example:
	// m_MyHitRegionPtr = new HitRegion(100, 100, 20, 25);
	HitRegion(double centerX, double centerY, double radiusX, double radiusY);

	// Creates hit volume, based on a polygon using the DOUBLE2 array
	HitRegion(const std::vector<DOUBLE2>& pntArr, bool close = true);

	// Creates a hit volume, based on an svg file
	// Example:
	// m_MyHitRegionPtr = new HitRegion(String("resources/level.svg"));
	HitRegion(const String& filePathRef);

	//---------------------------
	// Destructor
	//---------------------------
	virtual ~HitRegion();			

	//---------------------------
	// General Methods
	//---------------------------
	// Creates a rectangular HitRegion in object space
	bool CreateFromRect(double left, double top, double right, double bottom);		
	// Creates an elliptical HitRegion in object space
	bool CreateFromEllipse(double centerX, double centerY, double radiusX, double radiusY);		
	// Creates a polygon using the DOUBLE2 array
	bool CreateFromPolygon(const std::vector<DOUBLE2>& pntArr, bool close = true);
	// Load geometry from a file: Currently only a tiny subset of SVG is supported, namely groups and paths (but no arcs)
	bool CreateFromSVG(const String& filePathRef);
	// Returns true if the Geometries overlap in World space
	bool HitTest(HitRegion* regPtr) const;															
	// Returns true if geometry includes x,y in World Space
	bool HitTest(double x, double y) const;															
	// Returns true if geometry includes pt in World Space
	bool HitTest(DOUBLE2 pt) const;																	

	// Returns rectangular intersection of this HitRegion and regPtr in World Space
	RECT2 CollisionTest(HitRegion* regPtr) const;	
	
	// Returns rectangular intersection of this HitRegion and regPtr in World Space
	// Uses Raycast with HitRegion and four sides of the rect
	// This will NOT detect an intersection it the rect is completely inside or outside the HitRegion!
	// about twice as fast as CollisionTest(HitRegion* regPtr);	
	RECT2 CollisionTest(RECT2 rect);	
	
	// Returns the bounding rectangle of the geometry.
	RECT2 GetBounds() const;																			
	// Intersects this HitRegion with a ray. All points on the ray are p + v. 
	// Return number of hits. 
	// sense=1 only hits facing in the same direction as v
	// sense=-1 only hits facing in the opposite direction as v
	// sense=0 all hits
   // i.e. with dot(normal, v) * sense > 0
	int Raycast(DOUBLE2 startPoint, DOUBLE2 vector, HIT* hitArr, int hitArrSize, IntersectionMode intersectionMode);
 	// Positions the HitRegion at position x,y
	void SetPos(double x, double y);																	
	// Positions the HitRegion at position pt
	void SetPos(DOUBLE2 pt);		
	// Moves the HitRegion with dx and dy
	void Move(double dx, double dy);
    
	// Internal usage only.
    ID2D1TransformedGeometry* GetTransformedGeometry() const;
	// Internal usage only.
    ID2D1Geometry* GetGeometry() const;

	// the matrix is used to set the position, rotation and scale of the geometry
    // The matrix that will transform vertices of this geometry 
    // from object space to world space.
	void SetTransformMatrix(MATRIX3X2 matTrans);
	
	MATRIX3X2 GetTransformMatrix() const;
	// Exclude this HitRegion with the excludingMesh
	HitRegion* ExcludeMesh(HitRegion* excludingMeshPtr) const;										
	// Include the includingMesh with this HitRegion	
	HitRegion* UnionMesh(HitRegion* includingMeshPtr) const;											
	// InterSect the interSectingMesh with this HitRegion.
	// this can take some msecs if the HitRegion is complex	
	HitRegion* InterSectMesh(HitRegion* interSectingMeshPtr) const;		
	// XOR the mesh with this HitRegion
	HitRegion* XORMesh(HitRegion* meshPtr) const;														


private:
	//---------------------------
	// Private methods
	//---------------------------
	// Internal use only
	HitRegion();

	void CreateTransformedGeometry();
	enum class CombineMode{Union, Exclude, Intersect, XOr};
	HitRegion* Combine(HitRegion* meshPtr, CombineMode mode) const;
	void CheckIfCreated(ID2D1Geometry* collisionMeshPtr) const;
	void Simplify(int maxDegree=2, double flatteningTolerance=5);
	//---------------------------
	// Datamembers
	//---------------------------
	ID2D1Factory* m_D2DFactoryPtr;
	ID2D1Geometry* m_GeometryPtr;																//object spaced and simplified geometry
	ID2D1TransformedGeometry* m_TransformedGeometryPtr;											//world spaced, NOT view spaced
	MATRIX3X2 m_MatTransform;																	//used to create TransformedGeometry
	HRESULT m_HResult;
	HitOutline *m_HitOutlinePtr;																//used to perform Raycast
	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	HitRegion(const HitRegion& hrRef);				
	HitRegion& operator=(const HitRegion& hrRef);	
};


//-----------------------------------------------------------------
// SVGLoader Class
// http://www.digitalartsandentertainment.be/
//-----------------------------------------------------------------
class SVGLoader
{
public:
	//---------------------------
	// Constructor(s) and Destructor
	//---------------------------
	SVGLoader();
	virtual ~SVGLoader();
	
	//---------------------------
	// General Methods
	//---------------------------
	bool LoadGeometryFromSvgFile(const String& svgFilePathRef, ID2D1Geometry*& geometryPtrRef);

private:
	//---------------------------
	// Private methods
	//---------------------------
	bool ExtractTransformInformation(tstring& svgTextRef, tstring& sTransformInfoRef); 
	bool ExtractPathInformation(tstring& svgTextRef, tstring& sPathInfoRef); 
	bool ReadSvgFromData(ID2D1Factory* factoryPtr, tstring& sTransformInfoRef, tstring& sPathInfoRef, ID2D1Geometry*& geometryPtrRef);
	bool GetGeometryOrGroup(ID2D1Factory* factoryPtr, std::vector<ID2D1Geometry*>& childrenRef, ID2D1Geometry*& geometryPtrRef);
	MATRIX3X2 ReadTransform(tstring& sTransformInfoRef);
	bool ReadSvgPath(ID2D1Factory* factoryPtr, tstring& sPathInfoRef, ID2D1PathGeometry*& pathGeometryPtrRef);

	TCHAR WhiteSpaceMapper(TCHAR c);														// Replace all whitespace by space.

	// Skips any optional commas in the stream
	// SVG has a really funky format,
	// not sure this code works for all cases.
	// TODO: Test cases!
	void SkipSvgComma(tstringstream& ssRef, bool isRequired);
	double ReadSvgValue(tstringstream& ssRef, double defaultValue);
	double ReadSvgValue(tstringstream& ssRef, bool separatorRequired);

	DOUBLE2 ReadSvgPoint(tstringstream& ssRef);												// Reads a single point

	// Read the first point, 
	// taking into account relative and absolute positioning.
	// Stores this point, needed when path is closed
	// Advances the cursor if requested.
	DOUBLE2 FirstSvgPoint(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen, bool advance);
	// Read the next point, 
	// taking into account relative and absolute positioning.
	// Advances the cursor if requested.
	// Throws an exception if the figure is not open
	DOUBLE2 NextSvgPoint(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen, bool advance);

	DOUBLE2 NextSvgCoordX(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen);	// Reads next point, given only the new x coordinate
	DOUBLE2 NextSvgCoordY(tstringstream& ssRef, DOUBLE2& cursor, TCHAR cmd, bool isOpen);	// Reads next point, given only the new y coordinate 
	

	// -------------------------
	// Disabling default copy constructor and default assignment operator.
	// If you get a linker error from one of these functions, your class is internally trying to use them. This is
	// an error in your class, these declarations are deliberately made without implementation because they should never be used.
	// -------------------------
	SVGLoader(const SVGLoader& svgRef);				
	SVGLoader& operator=(const SVGLoader& svgRef);	
};

class DAEDLL_API InputManager
{
public:
	InputManager(void);
	~InputManager(void);

	// Not intended to be used by students
	void Initialize();
	// Not intended to be used by students
	void Update();
	// Not intended to be used by students
	//static 
	void SetEnabled(bool enabled);
	// Not intended to be used by students
	POINT GetMousePosition(bool previousFrame = false) const { return (previousFrame) ? m_OldMousePosition : m_CurrMousePosition; }
#ifdef _DEBUG
	void SetMousePosition(bool previousFrame, POINT pnt);
	void InputManager::SetMouseButtonDown(int button, bool previousFrame);
	void InputManager::SetMouseButtonDown_unsafe(int button, bool previousFrame);
#endif
	// Not intended to be used by students
	POINT GetMouseMovement() const { return m_MouseMovement; }
	// Not intended to be used by students
	void CursorVisible(bool visible) { ShowCursor(visible); }
	// Not intended to be used by students
	bool IsKeyboardKeyDown(int key, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsMouseButtonDown(int button, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsKeyboardKeyPressed(int key, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsMouseButtonPressed(int button, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsKeyboardKeyReleased(int key, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsMouseButtonReleased(int button, bool previousFrame = false) const;

private:
	
	//Removed static
	BYTE *m_pCurrKeyboardState;
	BYTE *m_pOldKeyboardState;
	BYTE *m_pKeyboardState0;
	BYTE *m_pKeyboardState1;
	bool m_KeyboardState0Active;
	POINT m_CurrMousePosition;
	POINT m_OldMousePosition;
	POINT m_MouseMovement;

	bool m_Enabled;

	// Not intended to be used by students
	bool UpdateKeyboardStates();
	// Not intended to be used by students
	bool IsKeyboardKeyDown_unsafe(int key, bool previousFrame = false) const;
	// Not intended to be used by students
	bool IsMouseButtonDown_unsafe(int button, bool previousFrame = false) const;

private:
	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	InputManager(const InputManager& t);
	InputManager& operator=(const InputManager& t);
};

class DAEDLL_API GameSettings
{
public:
	GameSettings(void);
	virtual ~GameSettings(void);
	// Defines the title that will appear in the window
	void SetWindowTitle(const String& titleRef);
	// Defines the width of the client area of the window (without borders)
	void SetWindowWidth(int width);
	// Defines the height of the client area of the window (without borders)
	void SetWindowHeight(int height);
	// Do you want a console?
	void EnableConsole(bool state);
	// True locks the framerate to the display vertical frequency (60Hz in most cases)
	void EnableVSync(bool state);
	// True enable smooth drawing and filling of shapes
	void EnableAntiAliasing(bool state);
	// Not intended to be used by students
	String GetWindowTitle();
	// Not intended to be used by students
	int GetWindowWidth();
	// Not intended to be used by students
	int GetWindowHeight();
	// Not intended to be used by students
	bool IsConsoleEnabled();
	// Not intended to be used by students
	bool IsVSync();
	// Not intended to be used by students
	bool IsAntiAliasingEnabled();

private:
	String	m_WindowTitle;
	int		m_WindowWidth;
	int		m_WindowHeight;
	bool	m_bEnableConsole;
	bool	m_bVSync;
	bool	m_bEnableAntiAliasing;

	// -------------------------
	// Disabling default copy constructor and default 
	// assignment operator.
	// -------------------------
	GameSettings(const GameSettings& t);
	GameSettings& operator=(const GameSettings& t);
};
