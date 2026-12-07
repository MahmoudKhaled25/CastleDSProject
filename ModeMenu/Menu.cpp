#include "Menu.h"

#include <conio.h>
#include <Windows.h>
#include <cstdlib>
#include <iostream>

using namespace std;

#define enter 13
#define esc   27
#define up    72
#define down  80

#define file_menu_x 30     // the column where the test files menu starts

void Menu::SetColor(int attr)
{
	SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), attr);
}

void Menu::GotoXY(int column, int line)
{
	COORD coord;
	coord.X = column;
	coord.Y = line;
	SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void Menu::DrawList(char* title,char items[][20],int count,int pos,int x)
{
	SetColor(0x07);
	GotoXY(x,0);
	cout << title;

	for (int i = 0; i < count; i++)
	{
		SetColor(0x07);
		if (i == pos)
		{
			SetColor(0x03);
		}
		GotoXY(x, i + 2);
		cout << items[i];
	}

	SetColor(0x07);
}

int Menu::Show(string& fileName)
{
	int pos = 0, filePos = 0, flag = 0, back = 0;
	char ch;

	char menu[2][20] = { "Interactive Mode", "Silent Mode" };

	// The 6 test files (weak -> strong): Test 1 --> TestFiles/TestFile1.txt , ...
	char files[6][20] = { "Test 1", "Test 2", "Test 3", "Test 4", "Test 5", "Test 6" };

	do {

		system("cls");
		DrawList("--------Mode--------", menu, 2, pos, 0);

		ch = _getch();

		if (ch == -32) {
			ch = _getch();
			if (ch == down) {
				pos++;
				if (pos > 1) {
					pos = 0;
				}
			}
			if (ch == up) {
				pos--;
				if (pos < 0) {
					pos = 1;
				}
			}
		}

		if (ch == enter) {

			// the test files menu appears beside the mode menu
			back = 0;
			do {

				system("cls");
				DrawList("--------Mode--------", menu, 2, pos, 0);
				DrawList("-----Test Files-----", files,6, filePos, file_menu_x);

				ch = _getch();

				if (ch == -32) {
					ch = _getch();
					if (ch == down) {
						filePos++;
						if (filePos > 5) {
							filePos = 0;
						}
					}
					if (ch == up) {
						filePos--;
						if (filePos < 0) {
							filePos = 5;
						}
					}
				}

				if (ch == enter) {
					flag = 1;
				}

				if (ch == esc) {
					back = 1;       // go back to the mode menu
				}

			} while (flag == 0 && back == 0);
		}

	} while (flag == 0);

	system("cls");

	fileName = string("TestFiles/TestFile") + (char)('1' + filePos) + ".txt";
	return pos;     // 0 = Interactive, 1 = Silent
}