#include<iostream>
#include<Windows.h>
#include<stdio.h>
#include<thread>
#include<vector>
#include<chrono>
#include<ctime>

using namespace std;
string tetromino[7];

int nScreenWidth = 80;
int nScreenHeight = 30;

int nFieldWidth = 12;
int nFieldHeight = 18;

unsigned char* pField = nullptr;


int Rotate(int px, int py, int r)
{
	int pi = 0;

	switch (r % 4)
	{
	case 0:
		pi = py * 4 + px;
		break;

	case 1:
		pi = 12 + py - (px * 4);
		break;

	case 2:
		pi = 15 - (py * 4) - px;
		break;

	case 3:
		pi = 3 - py + (px * 4);
		break;
	}

	return pi;
}


bool DoesPieceFit(int nPiece, int nRotation, int nX, int nY)
{
	for (int i = 0; i < 4; i++)
	{
		for (int j = 0; j < 4; j++)
		{
			int pi = Rotate(i, j, nRotation);
			int fi = (nY + j) * nFieldWidth + (nX + i);

			if (nX + i >= 0 && nX + i < nFieldWidth &&
				nY + j >= 0 && nY + j < nFieldHeight)
			{
				if (tetromino[nPiece][pi] == 'X'
					&& pField[fi] != 0)
					return false;
			}
		}
	}

	return true;
}

int main()
{

	char* screen = new char[nScreenWidth * nScreenHeight];

	HANDLE hConsole =
		CreateConsoleScreenBuffer(
			GENERIC_READ | GENERIC_WRITE,
			0,
			NULL,
			CONSOLE_TEXTMODE_BUFFER,
			NULL
		);

	SetConsoleActiveScreenBuffer(hConsole);

	DWORD dwBytesWritten = 0;



	// Tetromino pieces

	tetromino[0].append("..X.");
	tetromino[0].append("..X.");
	tetromino[0].append("..X.");
	tetromino[0].append("..X.");

	tetromino[1].append("....");
	tetromino[1].append(".XX.");
	tetromino[1].append(".XX.");
	tetromino[1].append("....");

	tetromino[2].append("..X.");
	tetromino[2].append(".XX.");
	tetromino[2].append(".X..");
	tetromino[2].append("....");

	tetromino[3].append(".X..");
	tetromino[3].append(".XX.");
	tetromino[3].append("..X.");
	tetromino[3].append("....");

	tetromino[4].append("....");
	tetromino[4].append(".X..");
	tetromino[4].append(".X..");
	tetromino[4].append(".XX.");

	tetromino[5].append("....");
	tetromino[5].append(".XX.");
	tetromino[5].append(".X..");
	tetromino[5].append(".X..");

	tetromino[6].append("..X.");
	tetromino[6].append(".XX.");
	tetromino[6].append("..X.");
	tetromino[6].append("....");



	// Field

	pField = new unsigned char[nFieldWidth * nFieldHeight];

	for (int x = 0;x < nFieldWidth;x++)
	{
		for (int y = 0;y < nFieldHeight;y++)
		{
			pField[y * nFieldWidth + x] =
				(x == 0 ||
					x == nFieldWidth - 1 ||
					y == nFieldHeight - 1)
				? 9 : 0;
		}
	}



	bool bKey[4];

	bool gameOver = false;


	int nCurrentPiece = rand() % 7;

	int nCurrentX = nFieldWidth / 2;
	int nCurrentY = 0;

	int nCurrentRotation = 0;


	bool nRotateHold = true;


	int speed = 20;
	int speedCounter = 0;

	bool forceDown = false;

	vector<int> vLines;

	int nScore = 0;



	while (!gameOver)
	{

		// clear frame
		for (int i = 0;i < nScreenWidth * nScreenHeight;i++)
			screen[i] = ' ';



		this_thread::sleep_for(50ms);


		speedCounter++;

		forceDown = (speedCounter == speed);



		// Input

		for (int k = 0;k < 4;k++)
		{
			bKey[k] =
				(0x8000 &
					GetAsyncKeyState(
						(unsigned char)("\x27\x25\x28Z"[k])))
				!= 0;
		}


		nCurrentX +=
			(bKey[0] &&
				DoesPieceFit(nCurrentPiece, nCurrentRotation,
					nCurrentX + 1, nCurrentY)) ? 1 : 0;


		nCurrentX -=
			(bKey[1] &&
				DoesPieceFit(nCurrentPiece, nCurrentRotation,
					nCurrentX - 1, nCurrentY)) ? 1 : 0;


		nCurrentY +=
			(bKey[2] &&
				DoesPieceFit(nCurrentPiece, nCurrentRotation,
					nCurrentX, nCurrentY + 1)) ? 1 : 0;



		if (bKey[3])
		{
			nCurrentRotation +=
				(nRotateHold &&
					DoesPieceFit(nCurrentPiece,
						nCurrentRotation + 1,
						nCurrentX, nCurrentY))
				? 1 : 0;

			nRotateHold = false;
		}
		else
			nRotateHold = true;



		if (forceDown)
		{
			speedCounter = 0;   // FIX


			if (DoesPieceFit(
				nCurrentPiece,
				nCurrentRotation,
				nCurrentX,
				nCurrentY + 1))
			{
				nCurrentY++;
			}

			else
			{


				// lock piece

				for (int i = 0;i < 4;i++)
					for (int j = 0;j < 4;j++)
						if (tetromino[nCurrentPiece]
							[Rotate(i, j, nCurrentRotation)]
							!= '.')
						{
							pField[
								(nCurrentY + j)
									* nFieldWidth +
									(nCurrentX + i)]
								=
								nCurrentPiece + 1;
						}



				// check lines

				for (int py = 0;py < 4;py++)
				{
					if (nCurrentY + py < nFieldHeight - 1)
					{
						bool line = true;


						for (int px = 1;
							px < nFieldWidth - 1;
							px++)
						{
							line &=
								pField[
									(nCurrentY + py)
										* nFieldWidth + px]
								!= 0;
						}


						if (line)
						{
							for (int px = 1;
								px < nFieldWidth - 1;
								px++)

								pField[
									(nCurrentY + py)
										* nFieldWidth + px]
								= 8;


							vLines.push_back(
								nCurrentY + py);
						}

					}
				}



				nScore += 25;


				if (!vLines.empty())
					nScore +=
					(1 << vLines.size()) * 100;



				nCurrentPiece = rand() % 7;

				nCurrentX = nFieldWidth / 2;

				nCurrentY = 0;

				nCurrentRotation = 0;



				gameOver =
					!DoesPieceFit(
						nCurrentPiece,
						nCurrentRotation,
						nCurrentX,
						nCurrentY);
			}
		}




		// Draw field


		for (int x = 0;x < nFieldWidth;x++)
		{
			for (int y = 0;y < nFieldHeight;y++)
			{
				screen[
					(y + 2) * nScreenWidth +
						(x + 2)]
					=
					" ABCDEFG=#"
					[pField[y * nFieldWidth + x]];
			}
		}



		// Draw current piece


		for (int i = 0;i < 4;i++)
		{
			for (int j = 0;j < 4;j++)
			{
				if (tetromino[nCurrentPiece]
					[Rotate(i, j, nCurrentRotation)]
					!= '.')
				{
					screen[
						(nCurrentY + j + 2)
							* nScreenWidth +
							(nCurrentX + i + 2)]
						=
						nCurrentPiece + 65;
				}
			}
		}


		

		if (!vLines.empty())
		{
			WriteConsoleOutputCharacterA(
				hConsole,
				screen,
				nScreenWidth * nScreenHeight,
				{ 0,0 },
				&dwBytesWritten);


			this_thread::sleep_for(400ms);



			for (auto& v : vLines)
			{
				for (int px = 1;
					px < nFieldWidth - 1;
					px++)
				{
					for (int py = v;
						py > 0;
						py--)
					{
						pField[
							py * nFieldWidth + px]
							=
							pField[
								(py - 1)
									* nFieldWidth + px];
					}

					pField[px] = 0;
				}
			}


			vLines.clear();
		}



		WriteConsoleOutputCharacterA(
			hConsole,
			screen,
			nScreenWidth * nScreenHeight,
			{ 0,0 },
			&dwBytesWritten);

	}


	CloseHandle(hConsole);


	cout << "Game Over!! Score: "
		<< nScore << endl;


	system("pause");


	return 0;
}