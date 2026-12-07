#pragma once
#include <string>


class Menu
{
private:
	void SetColor(int attr);              // color
	void GotoXY(int column, int line);     // move

	// Draw Menu
	void DrawList(char* title, char items[][20], int count, int pos, int x);

public:
	// Shows the menus. Returns the mode (0 --> Interactive, 1 --> Silent)
	// and puts the path of the chosen test file in fileName.
	int Show(std::string& fileName);
};