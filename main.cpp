#include <iostream>
#include<vector>
#include <string>
#include <cctype>

using namespace std;

class Level;


struct Position
{
	int r;
	int c;

	Position()  // needed this to get it to compile
	{
		r = 0;
		c = 0;
	}

	Position(int row, int col)
	{
		r = row;
		c = col;
	}

	bool operator==(const Position other)
	{
		if (r == other.r and c == other.c)
		{
			return true;
		}
		else
		{
			return false;
		}
	}
	void print()	// for debugging
	{
		cout << "row: " << r << " col: " << c << endl;
	}
};



class game_object
{
protected:
	char symbol;
public:
	game_object(char s)
	{
		symbol = s;
	}
	virtual ~game_object()
	{
	}
	char get_symbol()
	{
		return symbol;
	}
	void set_symbol(char sym)  // for guards to flip
	{
		symbol = sym;
	}


	virtual void process(Level& lev) = 0;
	virtual void print() = 0;
};



class EmptyTile : public game_object
{
public:
	EmptyTile() : game_object(' ')
	{
	}
	void process(Level& lev) override
	{
		//do nothing
	}
	void print() override
	{
		cout << "This is an empty tile." << endl;
	}
};
class Wall : public game_object
{
public:
	Wall() : game_object('#')
	{
	}
	void process(Level& lev) override
	{
		// do nothing;
	}
	void print() override
	{
		cout << "This is a wall." << endl;
	}
};
class Goal : public game_object
{
public:
	Goal() : game_object('$')
	{
	}
	void process(Level& lev) override
	{
		//do nothing
	}
	void print() override
	{
		cout << "This is the goal." << endl;
	}
};
class Door : public game_object
{
private:
	bool isOpen;
	char storedSymbol;

public:
	Door(char sym) : game_object(sym)  // R = Red Door and G = Green Door
	{
		isOpen = false;
		storedSymbol = sym;
	}
	void toggle()  //setter
	{
		isOpen = !isOpen;
	}
	bool getisOpen()  //getter
	{
		return isOpen;
	}
	void set_symbol()  // override???  
	{
		if (isOpen)
		{
			symbol = ' ';
		}
		else
		{
			symbol = storedSymbol;
		}
	}
	void process(Level& lev) override
	{
		//do nothing
	}
	void print() override
	{
		cout << "This is a door." << endl;
	}
	//Any thing with symbol?  R to open to R or G to open to G.  Maybe call set_symbol from game object?
	// if open, set symbol to space.  if closed, set symbol to stored symbol instance variable.
	// or override the get_symbol method from game_object?? 
	// check in guard line of sight... looking at ' ' right and not EmptyTile.
	

};
class Switch : public game_object
{
private:
	vector<Door*> doors;
public:
	Switch(char sym) : game_object(sym)    // r for red doors and g for green doors
	{
	}
	void addDoor(Door* d)
	{
		doors.push_back(d);
	}
	void activate()
	{
		for (Door* d : doors)
		{
			d->toggle();
			d->set_symbol();
		}
	}
	void process(Level& lev) override
	{
		//do nothing
	}
	void print() override
	{
		cout << "This is a switch." << endl;
	}
};


class Spy : public game_object
{
private:
	Position pos;
public:
	Spy(int r, int c) : game_object('@'), pos(r, c)
	{
	}
	Position getSpyPos()
	{
		return pos;
	}


	bool isValidLetter(char let)
	{
		if (let == 'A' || let == 'a' || let == 'W' || let == 'w' || let == 'D' || let == 'd' || let == 'S' || let == 's')
		{
			return true;
		}
		if (let == 'I' || let == 'i')
		{
			return true;
		}
		cout << "Invalid letter.  Try again." << endl;
		return false;
	}

	bool isValidMove(char direction, Level& lev);


	void moveSpy(char direction, Level& lev)		// change Level& to just Level??????????
	{
		if (direction == 'W' || direction == 'w')  // up
		{
			pos.r--;
		}
		else if (direction == 'A' || direction == 'a')  // left)
		{
			pos.c--;
		}
		else if (direction == 'S' || direction == 's')  // down
		{
			pos.r++;
		}
		else if (direction == 'D' || direction == 'd')  // right
		{
			pos.c++;
		}
		else
		{
			cout << "Invalid letter." << endl;  // should never get to this statement because of isValidLetter already checked.  Can delete.
		}
	}
	void process(Level& lev);

	void print() override
	{
		cout << "This is the spy." << endl;
	}

};


class Guard : public game_object
{
protected:
	Position guardPos;
public:
	Guard(char sym, int r, int c) : game_object(sym), guardPos(r, c)
	{
	}
	virtual ~Guard()
	{
	}
	Position getGuardPos()
	{
		return guardPos;
	}
	void setGuardPos(int r, int c)  // or take in Position
	{
		Position newPos = Position(r, c);
		guardPos = newPos;
	}
	virtual void process(Level& lev) = 0;
	virtual void print() = 0;

};

class LinearGuard : public Guard
{
public:
	LinearGuard(char sym, int r, int c) : Guard(sym, r, c)
	{
	}

	void process(Level& lev) override;
	void print() override
	{
		cout << "This is a Linear Guard who moves back and forth in a line." << endl;
	}

};

class PatrollingGuard : public Guard
{
public:
	PatrollingGuard(char sym, int r, int c) : Guard(sym, r, c)
	{
	}

	void process(Level& lev) override;
	void print() override
	{
		cout << "This is a Patrolling Guard who patrols an area." << endl;
	}

};

class Tile
{
private:
	game_object* actor;
	game_object* floor;
public:
	Tile()
	{
		floor = new EmptyTile;
		actor = nullptr;
	}
	Tile(game_object* a)
	{
		floor = new EmptyTile;
		actor = a;
	}
	Tile(game_object* a, game_object* f)
	{
		floor = f;
		actor = a;
	}
	~Tile()
	{
	}
	game_object* getActor()
	{
		return actor;
	}
	game_object* getFloor()
	{
		return floor;
	}
	void setActor(game_object* a)
	{
		actor = a;
	}
	void setFloor(game_object* f)
	{
		floor = f;
	}

};

class Level
{
private:
	string name;
	//vector<vector<game_object*>> board;
	vector<vector<Tile>> board;
	vector<Guard*> guardList;
	Spy* spy;


public:
	Level()
	{
		name = "Error";
	}

	Level(int difficulty)
	{
		if (difficulty == 1)
		{
			name = "A New Enemy";
			spy = new Spy(4, 1);

			PatrollingGuard* pg = new PatrollingGuard('>', 2, 1);
			guardList.push_back(pg);

			LinearGuard* lg = new LinearGuard('v', 1, 5);
			guardList.push_back(lg);

			// Initializing board with Tiles
			vector<Tile> row0;
			for (int c = 0; c < 9; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row0.push_back(t);
			}

			// row 1:
			vector<Tile> row1;
			Tile t = Tile(nullptr, new Wall());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(lg, new EmptyTile());  // linear guard previously instantiated
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new Wall());
			row1.push_back(t);

			// row 2:
			vector<Tile> row2;
			t = Tile(nullptr, new Wall());
			row2.push_back(t);
			t = Tile(pg, new EmptyTile());  // pg already instantiated
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new Wall());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new Wall());
			row2.push_back(t);

			// row 3: 
			vector<Tile> row3;
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);


			// row 4:  
			vector<Tile> row4;
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(spy, new EmptyTile());   // spy was initialized at top
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Goal());  // new Goal (4, 6)
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);

			// row 5 - all walls
			vector<Tile> row5;
			for (int c = 0; c < 9; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row5.push_back(t);
			}
			
			board.push_back(row0);
			board.push_back(row1);
			board.push_back(row2);
			board.push_back(row3);
			board.push_back(row4);
			board.push_back(row5);

			
		}
		else if (difficulty == 2)
		{
			name = "The Truth of the Weapon";
			spy = new Spy(5, 2);
			PatrollingGuard* pg1 = new PatrollingGuard('^', 4, 1);
			guardList.push_back(pg1);
			PatrollingGuard* pg2 = new PatrollingGuard('<', 5, 9);
			guardList.push_back(pg2);
			LinearGuard* lg = new LinearGuard('v', 1, 5);
			guardList.push_back(lg);

			// row 0: all walls
			vector<Tile> row0;
			for (int c = 0; c < 11; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row0.push_back(t);
			}

			// row 1:
			vector<Tile> row1;
			Tile t = Tile(nullptr, new Wall());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new Wall());
			row1.push_back(t);
			t = Tile(lg, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new Wall());
			row1.push_back(t);

			// row 2:
			vector<Tile> row2;
			t = Tile(nullptr, new Wall());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new Wall());
			row2.push_back(t);

			// row 3:
			vector<Tile> row3;
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);


			// row 4:
			vector<Tile> row4;
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(pg1, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Goal());  //   GOAl - constructor need pos?
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);


			// row 5:
			vector<Tile> row5;
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(spy, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());  
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(pg2, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			
			// row 6:
			vector<Tile> row6;
			t = Tile(nullptr, new Wall());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new Wall());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new Wall());
			row6.push_back(t);

			// row 7:
			vector<Tile> row7;
			t = Tile(nullptr, new Wall());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new Wall());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new Wall());
			row7.push_back(t);

			// row 8: all walls
			vector<Tile> row8;
			for (int c = 0; c < 11; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row8.push_back(t);
			}

			board.push_back(row0);
			board.push_back(row1);
			board.push_back(row2);
			board.push_back(row3);
			board.push_back(row4);
			board.push_back(row5);
			board.push_back(row6);
			board.push_back(row7);
			board.push_back(row8);


		//		board = {
		//			{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},  //0
		//			{'#', ' ', ' ', ' ', '#', 'v', ' ', ' ', ' ', ' ', '#'},  //1
		//			{'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},  //2
		//			{'#', ' ', ' ', ' ', ' ', ' ', '#', ' ', ' ', ' ', '#'},  //3
		//			{'#', '^', ' ', ' ', '#', ' ', '$', ' ', ' ', ' ', '#'},  //4
		//			{'#', ' ', '@', '#', '#', '#', '#', ' ', ' ', '<', '#'},  //5
		//			{'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '#'},  //6
		//			{'#', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ', '#'},  //7
		//			{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},  //8

		}
		else if (difficulty == 3)
		{
			name = "Doors and Switches";
			spy = new Spy(5, 2);
			PatrollingGuard* pg = new PatrollingGuard('^', 4, 1);
			guardList.push_back(pg);
			LinearGuard* lg = new LinearGuard('v', 1, 7);
			guardList.push_back(lg);
						
			Door* dr1 = new Door('R');
			Door* dr2 = new Door('R');
			Switch* swr = new Switch('r');
			swr->addDoor(dr1);
			swr->addDoor(dr2);
			Door* dg1 = new Door('G');
			Door* dg2 = new Door('G');
			Switch* swg = new Switch('g');
			swg->addDoor(dg1);
			swg->addDoor(dg2);

			// row 0: all walls
			vector<Tile> row0;
			for (int c = 0; c < 11; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row0.push_back(t);
			}

			// row 1:
			vector<Tile> row1;
			Tile t = Tile(nullptr, new Wall());
			row1.push_back(t);
			t = Tile(nullptr, swr);
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new Wall());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(lg, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row1.push_back(t);
			t = Tile(nullptr, new Wall());
			row1.push_back(t);

			// row 2:
			vector<Tile> row2;
			t = Tile(nullptr, new Wall());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, dr1);
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row2.push_back(t);
			t = Tile(nullptr, new Wall());
			row2.push_back(t);

			// row 3:
			vector<Tile> row3;
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, dg1);
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row3.push_back(t);
			t = Tile(nullptr, new Wall());
			row3.push_back(t);

			// row 4:
			vector<Tile> row4;
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(pg, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, swg);
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Goal());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row4.push_back(t);
			t = Tile(nullptr, new Wall());
			row4.push_back(t);

			// row 5:
			vector<Tile> row5;
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(spy, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);
			t = Tile(nullptr, dr2);
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row5.push_back(t);
			t = Tile(nullptr, new Wall());
			row5.push_back(t);

			// row 6:
			vector<Tile> row6;
			t = Tile(nullptr, new Wall());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new Wall());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row6.push_back(t);
			t = Tile(nullptr, new Wall());
			row6.push_back(t);

			// row 7:
			vector<Tile> row7;
			t = Tile(nullptr, new Wall());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, dg2);
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new EmptyTile());
			row7.push_back(t);
			t = Tile(nullptr, new Wall());
			row7.push_back(t);
		
			//last row
			vector<Tile> row8;
			for (int c = 0; c < 11; c++)
			{
				Tile t = Tile(nullptr, new Wall());
				row8.push_back(t);
			}

			board.push_back(row0);
			board.push_back(row1);
			board.push_back(row2);
			board.push_back(row3);
			board.push_back(row4);
			board.push_back(row5);
			board.push_back(row6);
			board.push_back(row7);
			board.push_back(row8);
		}
		else
		{
			cout << "error" << endl;
		}
	}



	//		board = {
	//			{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},  //0
	//			{'#', 'r', ' ', ' ', '#', ' ', ' ', 'v', ' ', ' ', '#'},  //1
	//			{'#', ' ', ' ', ' ', 'R', ' ', ' ', ' ', ' ', ' ', '#'},  //2
	//			{'#', ' ', ' ', ' ', '#', ' ', 'G', ' ', ' ', ' ', '#'},  //3
	//			{'#', '^', ' ', 'g', '#', ' ', '$', ' ', ' ', ' ', '#'},  //4
	//			{'#', ' ', '@', '#', '#', '#', 'R', ' ', ' ', ' ', '#'},  //5
	//			{'#', ' ', ' ', ' ', '#', ' ', ' ', ' ', ' ', ' ', '#'},  //6
	//			{'#', ' ', ' ', ' ', 'G', ' ', ' ', 'r', ' ', ' ', '#'},  //7
	//			{'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'},  //8


	~Level()
	{
		for (int r = 0; r < board.size(); r++)
		{
			for (int c = 0; c < board[r].size(); c++)
			{
				Tile temp = board[r][c];
				game_object* a = temp.getActor();
				game_object* f = temp.getFloor();
				delete a;
				delete f;
			}
		}
	}


	string getName()
	{
		return name;
	}
	Spy* getSpy()
	{
		return spy;
	}



	//void setSquare(game_object* obj, int row, int col)
	//{
	//	// delete board[row][col];  // delete the old object to avoid memory leaks
	//	board[row][col] = obj;
	//}
	

	void moveActor(Position oldPos, Position newPos)
	{
		game_object* a = board[oldPos.r][oldPos.c].getActor();
		board[newPos.r][newPos.c].setActor(a);
		board[oldPos.r][oldPos.c].setActor(nullptr);
	}

	char getCharacter(int r, int c)
	{
		Tile temp = board[r][c];
		game_object* a = temp.getActor();
		game_object* f = temp.getFloor();
		if (a != nullptr)
		{
			return a->get_symbol();
		}
		return f->get_symbol();
	}

	// Use instead of board[][] all the time
	Tile get_tile(int r, int c)
	{
		return board[r][c];
	}

	void printBoard()
	{
		for (vector<Tile> row : board)
		{
			for (Tile t : row)
			{
				if (t.getActor() != nullptr)  // an actor on it
				{
					cout << t.getActor()->get_symbol();
				}
				else
				{
					cout << t.getFloor()->get_symbol();
				}
			}
			cout << endl;
		}
	}

	void checkIsOnSwitch(Position p)
	{
		char sym = get_tile(p.r, p.c).getFloor()->get_symbol();
		if (sym == 'r')
		{
			game_object* f = get_tile(p.r, p.c).getFloor();
			Switch* sw = dynamic_cast<Switch*>(f);
			if (sw != nullptr)
			{
				sw->activate();
			}
		}
		else if (sym == 'g')
		{
			game_object* f = get_tile(p.r, p.c).getFloor();
			Switch* sw = dynamic_cast<Switch*>(f);
			if (sw != nullptr)
			{
				sw->activate();
			}
		}
	}

	void processSpy()
	{
		Position oldPos = spy->getSpyPos();
		spy->process(*this);
		moveActor(oldPos, spy->getSpyPos());
		Position pos = spy->getSpyPos();
		checkIsOnSwitch(pos);

	}

	void processGuards()
	{
		for (Guard* g : guardList)
		{
			Position oldPos = g->getGuardPos();
			g->process(*this);
			moveActor(oldPos, g->getGuardPos());
			Position pos = g->getGuardPos();
			checkIsOnSwitch(pos);
		}
	}


	bool checkWin()
	{
		Position spyPos = spy->getSpyPos();
		Tile t = board[spyPos.r][spyPos.c];
		if (t.getFloor()->get_symbol() == '$')
		{
			printBoard();
			cout << "You win!  You got the goal!" << endl;
			return true;
		}
		return false;
	}

	bool checkLoss()
	{
		//If spyPos == any guard Position
		Position spyPos = spy->getSpyPos();
		for (Guard* g : guardList)
		{
			if (g->getGuardPos() == spyPos)
			{
				printBoard();
				cout << "You got captured by a guard." << endl;
				return true;
			}
		}

		// CHECK LINE OF SIGHT!!  

		for (Guard* g : guardList)
		{
			char symbol = g->get_symbol();
			Position pos = g->getGuardPos();
			if (symbol == '>')  // traverse cols ++
			{
				int i = pos.c + 1;
				while (true)
				{
					game_object* a = board[pos.r][i].getActor();
					if (a != nullptr)
					{
						if (a->get_symbol() == '@')
						{
							printBoard();
							cout << "One of the guards can see you! You are not the Ultimate Spy." << endl;
							return true;
						}
						else
						{
							break;  //guard
						}
					}
					game_object* f = board[pos.r][i].getFloor();
					if (f->get_symbol() == ' ')   // Modify to Check open doors and switches later??
					{
						i++;
					}
					else  // floor is wall or goal or switch
					{
						break;
					}

				}
			}
			else if (symbol == '<')  // travers cols --
			{
				int i = pos.c - 1;
				while (true)
				{
					game_object* a = board[pos.r][i].getActor();
					if (a != nullptr)
					{
						if (a->get_symbol() == '@')
						{
							printBoard();
							cout << "One of the guards can see you! You are not the Ultimate Spy." << endl;
							return true;
						}
						else
						{
							break;  //guard
						}
					}
					game_object* f = board[pos.r][i].getFloor();
					if (f->get_symbol() == ' ')   // Modify to Check open doors and switches later??
					{
						i--;
					}
					else  // floor is wall or goal or switch
					{
						break;
					}
				}
			}
			else if (symbol == '^')  // travers rows --
			{
				int i = pos.r - 1;
				while (true)
				{
					game_object* a = board[i][pos.c].getActor();
					if (a != nullptr)
					{
						if (a->get_symbol() == '@')
						{
							printBoard();
							cout << "One of the guards can see you! You are not the Ultimate Spy." << endl;
							return true;
						}
						else
						{
							break;  //guard
						}
					}
					game_object* f = board[i][pos.c].getFloor();
					if (f->get_symbol() == ' ')   // Modify to Check open doors and switches later??
					{
						i--;
					}
					else  // floor is wall or goal or switch
					{
						break;
					}
				}
			}
			else if (symbol == 'v')  // travers rows ++
			{
				int i = pos.r + 1;
				while (true)
				{
					game_object* a = board[i][pos.c].getActor();
					if (a != nullptr)
					{
						if (a->get_symbol() == '@')
						{
							printBoard();
							cout << "One of the guards can see you! You are not the Ultimate Spy." << endl;
							return true;
						}
						else
						{
							break;  //guard
						}
					}
					game_object* f = board[i][pos.c].getFloor();
					if (f->get_symbol() == ' ')   // Modify to Check open doors and switches later??
					{
						i++;
					}
					else  // floor is wall or goal or switch
					{
						break;
					}

				}
			}
		}
		return false;
	}
};



// Methods that need individual class AND LEVEL

void Spy::process(Level& lev)
{
	string direction;
	char dir;
	bool validLetter = false;
	bool validMove = false;
	do
	{
		cout << "Which way do you want to move? A/W/S/D: I to Inspect." << endl;
		getline(cin, direction);
		if (direction.empty())
		{
			continue;
		}
		dir = direction[0];
		validLetter = isValidLetter(dir);
		if (validLetter)
		{
			validMove = isValidMove(dir, lev);
		}

	} while (!(validLetter && validMove));

	moveSpy(dir, lev);  // spyPos changed but not LEVEL yet.  will happen in process()

}

void LinearGuard::process(Level& lev)
{
	if (symbol == '<')
	{
		// check left
		char temp = lev.getCharacter(guardPos.r, guardPos.c - 1);
		if (temp == '#' || temp == '$')
		{
			// flip guard symbol
			set_symbol('>');
		}
	}
	else if (symbol == '>')
	{
		// check right
		char temp = lev.getCharacter(guardPos.r, guardPos.c + 1);
		if (temp == '#' || temp == '$')
		{
			// flip guard symbol
			set_symbol('<');
		}
	}
	else if (symbol == '^')
	{
		char temp = lev.getCharacter(guardPos.r - 1, guardPos.c);
		if (temp == '#' || temp == '$')
		{
			set_symbol('v');
		}
	}
	else if (symbol == 'v')
	{
		char temp = lev.getCharacter(guardPos.r + 1, guardPos.c);
		if (temp == '#' || temp == '$')
		{
			set_symbol('^');
		}
	}
	else
	{
		cout << "Error with guard symbol and checking to see if need to flip" << endl;
	}


	if (symbol == '<')
	{
		guardPos.c--;
	}
	else if (symbol == '>')
	{
		guardPos.c++;
	}
	else if (symbol == '^')
	{
		guardPos.r--;
	}
	else if (symbol == 'v')
	{
		guardPos.r++;
	}
}
void PatrollingGuard::process(Level& lev)
{
	if (symbol == '<')
	{
		// check left
		char temp = lev.getCharacter(guardPos.r, guardPos.c - 1);
		if (temp == '#' || temp == '$')
		{
			//rotate
			set_symbol('^');
		}
	}
	else if (symbol == '>')
	{
		// check right
		char temp = lev.getCharacter(guardPos.r, guardPos.c + 1);
		if (temp == '#' || temp == '$')
		{
			set_symbol('v');
		}
	}
	else if (symbol == '^')
	{
		// check up
		char temp = lev.getCharacter(guardPos.r - 1, guardPos.c);
		if (temp == '#' || temp == '$')
		{
			set_symbol('>');
		}
	}
	else if (symbol == 'v')
	{
		// check down
		char temp = lev.getCharacter(guardPos.r + 1, guardPos.c);
		if (temp == '#' || temp == '$')
		{
			set_symbol('<');
		}
	}
	else
	{
		cout << "Error with guard symbol and checking to see if need to ROTATE" << endl;
	}

	//  Can move the following to a method in Guard superclass... 

	if (symbol == '<')
	{
		guardPos.c--;
	}
	else if (symbol == '>')
	{
		guardPos.c++;
	}
	else if (symbol == '^')
	{
		guardPos.r--;
	}
	else if (symbol == 'v')
	{
		guardPos.r++;
	}

}

bool Spy::isValidMove(char direction, Level& lev)
{
	{

		if (direction == 'W' || direction == 'w')  // up
		{
			char temp = lev.getCharacter(pos.r - 1, pos.c);
			if (temp == '#' || temp == 'R' || temp == 'G')
			{

				cout << "Can't move up.  Try again." << endl;    // CAn change to check collision with guard too.
				return false;
			}
		}
		else if (direction == 'A' || direction == 'a')  // left)
		{
			char temp = lev.getCharacter(pos.r, pos.c - 1);
			if (temp == '#' || temp == 'R' || temp == 'G')
			{
				cout << "Can't move left. Try again." << endl;
				return false;
			}
		}
		else if (direction == 'S' || direction == 's')  // down
		{
			char temp = lev.getCharacter(pos.r + 1, pos.c);
			if (temp == '#' || temp == 'R' || temp == 'G')
			{
				cout << "Can't move down. Try again." << endl;
				return false;
			}
		}
		else if (direction == 'D' || direction == 'd')  // right
		{
			char temp = lev.getCharacter(pos.r, pos.c + 1);
			if (temp == '#' || temp == 'R' || temp == 'G')
			{
				cout << "Can't move right. Try again." << endl;
				return false;
			}
		}
		else if (direction == 'I' || direction == 'i')  // INSPECT and do not use up a turn.
		{
			cout << "What row: " << endl;
			string row;
			getline(cin, row);
			int r = stoi(row);
			cout << "What col: " << endl;
			string col;
			getline(cin, col);
			int c = stoi(col);
			game_object* a = lev.get_tile(r, c).getActor();
			if (a != nullptr)
			{
				a->print();
			}
			else
			{
				game_object* f = lev.get_tile(r, c).getFloor();
				f->print();
			}
			return false;

		}
		return true;
	}
}


int main()
{
	cout << "Welcome to Ultra - Spy!" << endl;
	bool wantsToPlay = true;
	bool isValidInput;
	int difficulty = 0;

	while (wantsToPlay == true)
	{
		do
		{
			cout << "\n\nSelect a level: " << endl;
			cout << "\n1. A New Enemy" << endl;
			cout << "2. The Truth of the Weapon" << endl;
			cout << "3. Doors and Switches" << endl;

			string input;
			getline(cin, input);

			if (input.length() == 1)
			{
				if (input.compare("1") == 0)
				{
					cout << "You have chosen Level 1: A New Enemy." << endl;
					difficulty = 1;
					isValidInput = true;
				}
				else if (input.compare("2") == 0)
				{
					cout << "You have chosen Level 2: The Truth of the Weapon." << endl;
					difficulty = 2;
					isValidInput = true;
				}
				else if (input.compare("3") == 0)
				{
					cout << "You have chosen Level 3: Doors and Switches." << endl;
					difficulty = 3;
					isValidInput = true;
				}
				else
				{
					cout << "Invalid number. Please try again." << endl;
					isValidInput = false;
				}
			}
			else  // length > 1 so user entered name of level
			{
				for (char& c : input)
				{
					c = tolower(c);
				}
				if (input.compare("a new enemy") == 0)
				{
					cout << "You have chosen Level 1: A New Enemy." << endl;
					difficulty = 1;
					isValidInput = true;
				}
				else if (input.compare("the truth of the weapon") == 0)
				{
					cout << "You have chosen Level 2: The Truth of the Weapon." << endl;
					difficulty = 2;
					isValidInput = true;
				}
				else if (input.compare("doors and switches") == 0)
				{
					cout << "You have chosen Level 3: Doors and Switches." << endl;
					cout << "R = closed Red Door.  r = Red Switch." << endl;
					cout << "G = closed Green Door.  g = Green Switch." << endl;
					difficulty = 3;
					isValidInput = true;
				}
				else
				{
					cout << "Invalid title. Please try again. " << endl;
					isValidInput = false;
				}
			}
		} while (isValidInput == false);


		Level lev = Level(difficulty);

		bool isRunning = true;
		bool isWin = false;
		bool isLoss = false;

		while (isRunning)
		{
			lev.printBoard();

			lev.processSpy();

			isWin = lev.checkWin();
			isLoss = lev.checkLoss();

			if (isWin == false && isLoss == false)
			{
				lev.processGuards();
				isWin = lev.checkWin();
				isLoss = lev.checkLoss();
			}
			if (isWin == true || isLoss == true)
			{
				isRunning = false;
				lev.printBoard();     // show final result
			}

			// lev.refresh();
		}
		cout << "Game over." << endl;
		cout << "Do you want to play again? Y/N: " << endl;
		string playAgain;
		getline(cin, playAgain);
		if (playAgain[0] == 'N' || playAgain[0] == 'n')
		{
			wantsToPlay = false;
		}
	}

	cout << "Thanks for playing!\n" << endl;
}