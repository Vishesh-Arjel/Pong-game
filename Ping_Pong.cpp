#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
using namespace std;

struct loc {
	int x, y;
};

class bounce {
private:
	const int width = 45;
	const int height = 10;
	loc object;
	loc bar1[4];
	loc bar2[4];
	string direction = "downright";
	char player1 = ' ';
	char player2 = ' ';
	bool run = true;
	HANDLE s = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_CURSOR_INFO ci;
	

public:

	bounce() {
		object.x = width / 2;
		object.y = height / 2;
		for (int i = 0; i < 4; ++i){
			bar1[i].x = 2;
			bar1[i].y = i + 3;
			bar2[i].x = width - 1;
			bar2[i].y = i + 3;
		}
	}

	void draw() {
		cout << "\x1b[H";
		GetConsoleCursorInfo(s, &ci);
		ci.bVisible = 0;
		SetConsoleCursorInfo(s, &ci);
		
		/* top wall */

		for (int i = 0; i < width + 2; ++i) {
			cout << '#';
		}
		cout << endl;
		
		/* printing middle body */

		for (int i = 0; i < height; ++i) {
			for (int j = 0; j < width + 2; ++j) {
				
				bool printed = false;
				
				for (int k = 0; k < 4; ++k){
					if (bar1[k].x == j && bar1[k].y == i){
						SetConsoleTextAttribute(s, 0x09);
						cout << 'H';
						SetConsoleTextAttribute(s, 0x0F);
						printed = true;
						break;
					}	
				}
				
				for (int k = 0; k < 4; ++k){
					if (j == bar2[k].x && i == bar2[k].y){
						SetConsoleTextAttribute(s, 0x04);
						cout << 'H';
						SetConsoleTextAttribute(s, 0x0F);
						printed = true;
						break;
					}	
				}
				
				if(!printed){
					if (j == 0) {
						cout << '#';
					}
					else if (j == width + 1) {
						cout << '#';
					}
					else if (object.x == j && object.y == i) {
						cout << 'o';
					}
					else if (j == width/2 + 1){
						SetConsoleTextAttribute(s, 0x08);
						cout << '|';
						SetConsoleTextAttribute(s, 0x0F);
					}
					else {
						cout << ' ';
					}
				}
			}
			cout << endl;
		}

		/* bottom wall */

		for (int i = 0; i < width + 2; ++i) {
			cout << '#';
		}
		cout << endl;
	}

	void input() {
		if (_kbhit()) {
			switch(_getch()){
				case 'x':
					run = false;
					break;
				
				case 'w':
					player1 = 'u';
					break;
				
				case 's':
					player1 = 'd';
					break;
				
				case 'i':
					player2 = 'u';
					break;
				
				case 'k':
					player2 = 'd';
					break;
				
			}
		}
	}

	void logic() {
		
		/* for moving the object */

		if (direction == "upleft") {
			object.x -= 1;
			object.y -= 1;
		}
		if (direction == "upright") {
			object.x += 1;
			object.y -= 1;
		}
		if (direction == "downleft") {
			object.x -= 1;
			object.y += 1;
		}
		if (direction == "downright") {
			object.x += 1;
			object.y += 1;
		}
		if (player1 == 'u' && bar1[0].y > 0) {
			for (int i = 0; i < 4; ++i) {
				bar1[i].y -= 1;
				player1 = ' ';
			}
		}
		if (player1 == 'd' && bar1[3].y < height - 1) {
			for (int i = 0; i < 4; ++i) {
				bar1[i].y += 1;
				player1 = ' ';
			}
		}
		if (player2 == 'u'&& bar2[0].y > 0) {
			for (int i = 0; i < 4; ++i) {
				bar2[i].y -= 1;
				player2 = ' ';
			}
		}
		if (player2 == 'd' && bar2[3].y < height - 1) {
			for (int i = 0; i < 4; ++i) {
				bar2[i].y += 1;
				player2 = ' ';
			}
		}

		if (object.x == width) {
			object.x = width / 2;
			object.y = height / 2;
			for (int i = 0; i < 4; ++i){
				bar1[i].x = 2;
				bar1[i].y = i + 3;
				bar2[i].x = width - 1;
				bar2[i].y = i + 3;
			}
			system("pause");
		}
		if (object.x == 1) {
			object.x = width / 2;
			object.y = height / 2;
			for (int i = 0; i < 4; ++i){
				bar1[i].x = 2;
				bar1[i].y = i + 3;
				bar2[i].x = width - 1;
				bar2[i].y = i + 3;
			}
			system("pause");
		}
		
		/* for detecting collisions */
		
		if (object.y == height - 1) {
			if (direction == "downleft") direction = "upleft";

			if (direction == "downright") direction = "upright";
		}
		if (object.y == 0) {

			if (direction == "upleft") direction = "downleft";

			if (direction == "upright") direction = "downright";
		}
		for (int i = 0; i < 4; ++i) {
			if (bar1[i].x + 1 == object.x && bar1[i].y == object.y) {
				
				if (direction == "upleft") direction = "upright";

				if (direction == "downleft") direction = "downright";
				
			}
		}
		for (int i = 0; i < 4; ++i) {
			if (bar2[i].x - 1 == object.x && bar2[i].y == object.y) {
				
				if (direction == "upright") direction = "upleft";

				if (direction == "downright") direction = "downleft";	
				
			}
		}
	}

	void Run() {
		while (run) {
			draw();
			input();
			logic();
			Sleep(10);
		}
		system("pause");
	}
};

int main() {
	bounce b;
	b.Run();
}
