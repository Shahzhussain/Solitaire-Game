#include <iostream>
#include <iomanip>
#include<cstring>
#include <windows.h>
#include<Ctime>
#include<string>
#include <chrono>
#include <thread>
#include<cstdlib>
using namespace std;

//static variables to initialise the value of each suit and decksize
static int heart = 1;
static int diamond = 2;
static int club = 3;
static int spade = 4;
static int deckSize = 52;



class Command
{
private:
	bool showtop;// if you want to show top card
	string data; // stores complete command
	char work; // action to  be taken
	char dest;
	char src;
	int DestIndx;
	int SrcIndx;
	int count; //num of cards to be moved



public:
	Command() : showtop(false), data("0"), work(0), dest(0), src(0), DestIndx(0), SrcIndx(0), count(0) {}

	Command(string s) : showtop(false), data(s), work(0), dest(0), src(0), DestIndx(0), SrcIndx(0), count(0) {}

	bool CommandCheck() // Parsing command and setting all command variables accordingly
	{
		int i = 0;

		// Remove leading spaces
		while (data[i] == ' ') {
			i++;
		}

		// Check if right command
		if (data[i] != 's' && data[i] != 'z' && data[i] != 'm' && data[i] != 'S' && data[i] != 'Z' && data[i] != 'M') {
			return false; 
		}
		// save input command
		char workinput = data[i++];
		while (data[i] == ' ') {
			i++;
		}

		// Handle 's' or 'z' commands
		if (workinput == 's' || workinput == 'z' || workinput == 'S' || workinput == 'Z') {
			if (data[i] != 0) {
				return false; 
			}
			work = workinput; 
			return true;
		}

		// Handle 'm' or 'M' commands
		if (workinput == 'm' || workinput == 'M') {
			while (data[i] == ' ') {
				i++;
			}

			// Check for valid source/destination characters
			if (data[i] != 'w' && data[i] != 'c' && data[i] != 'f' && data[i] != 'W' && data[i] != 'C' && data[i] != 'F') {
				return false; 
			}

			src = data[i++];
			if (!ParseSource(i)) {// checks for complete source validity
				return false; // 
			}

			// Skip spaces and check for comma
			while (data[i] == ' ') {
				i++;
			}

			// Missing comma
			if (data[i] != ',') {
				return false; 
			}
			i++;

			// Skip spaces and check for destination
			while (data[i] == ' ') {
				i++;
			}
			if (!ParseDestination(i)) {// Invalid destination parsing
				return false; 
			}

			// Check for movements conditions
			if (!ValidateMoveConditions()) {
				return false; 
			}

			// Skip spaces and check for count
			while (data[i] == ' ') {
				i++;
			}
			if (data[i] != ',') {
				return false; // Missing comma before count
			}
			i++;

			while (data[i] == ' ') {
				i++;
			}
			if (!ParseCount(i)) {
				return false; // Invalid count parsing
			}

			// Final check for remaining data
			while (data[i] == ' ') 
			{
				i++;
			}
			if (data[i] != 0) {
				ResetCommandVariables(); // Reset if there's extra data
				return false; // Extra data after command
			}
		}

		work = 'm'; // Set work to move
		return true;
	}

	// Helper function to parse the source
	bool ParseSource(int& i) {
		// Check for source type
		if (src == 'c' || src == 'C') {// Parse column index
			if (data[i] >= '1' && data[i] <= '7') {
				SrcIndx = data[i] - '0' - 1; // adjust for zero-based index
				i++;
				return true;
			}
		}
		else if (src == 'f' || src == 'F') {// Parse foundation index
			if (data[i] >= '1' && data[i] <= '4') {
				SrcIndx = data[i] - '0' - 1; // adjust for zero-based index
				i++;
				return true;
			}
		}
		else if (src == 'w' || src == 'W') {	// Handle waste pile
			return true;// In this case, we don't need an index, just return true
		}
		src = 0; // Reset src if invalid
		return false;
	}

	// Helper function to parse the destination
	bool ParseDestination(int& i) {
		dest = data[i++];
		// Check for destination type
		if (dest == 'c' || dest == 'C') {
			// Parse column index
			if (data[i] >= '1' && data[i] <= '7') {
				DestIndx = data[i] - '0' - 1; // Adjust for zero-based index
				i++;
				return true;
			}
		}
		else if (dest == 'f' || dest == 'F') {
			// Parse foundation index
			if (data[i] >= '1' && data[i] <= '4') {
				DestIndx = data[i] - '0' - 1; // Adjust for zero-based index
				i++;
				return true;
			}
		}
		dest = 0; // Reset dest if invalid
		return false;
	}

	// Helper function to validate move conditions
	bool ValidateMoveConditions() {
		if ((dest == 'f' || dest == 'F') && (src == 'F' || src == 'f')) {
			return false; // Cannot move between foundations
		}
		if ((dest == 'c' || dest == 'C') && (src == 'c' || src == 'C') && SrcIndx == DestIndx) {
			return false; // Cannot move from the same column
		}
		return true;
	}

	// Helper function to parse the count
	bool ParseCount(int& i) {
		// Check if the first character is a digit between '1' and '9'
		if (data[i] >= '1' && data[i] <= '9') {
			count = data[i] - '0'; // Store the first digit
			i++;

			// Check for a second digit
			if (data[i] >= '0' && data[i] <= '3' && count == 1) {
				count = count * 10 + (data[i] - '0'); // Combine to form a two-digit number
				i++;
			}

			return true; 
		}

		// Reset if invalid
		src = 0;
		dest = 0;
		SrcIndx = 0;
		DestIndx = 0;
		return false;
	}

	// Helper function to reset command variables
	void ResetCommandVariables() {
		src = 0;
		dest = 0;
		SrcIndx = 0;
		DestIndx = 0;
		count = 0;
	}


	//getters used to access the variables stored in command class elsewhere in the program mainly in the process command fnction in game class
	char getwork()
	{
		return work;
	}

	char getDest()
	{
		return dest;
	}

	char getSrc()
	{
		return src;
	}

	int getDestIndex()
	{
		return DestIndx;
	}

	int getSrcIndex()
	{
		return SrcIndx;
	}

	int getCount()
	{
		return count;
	}

	bool getColTopShow()
	{
		return showtop;
	}

	void setColTopShow()
	{
		showtop = true;
	}

	~Command(){}
};

//card class to store the data of each solitaire card
class card
{
private:
	int rank;
	bool show; //to determine whether card shoud be shown
	int suit;

	static void outputCard(ostream& out, const card& c) {
		string color = getColor(c.suit);
		string suitName = getSuitName(c.suit);
		out << color << getRankSymbol(c.rank) << suitName << " " << "\033[37m"; // Reset color
	}

	// Function to get the color based on the suit
	static string getColor(int suit) {
		if (suit == heart || suit == diamond) {
			return "\033[31m"; // Red for hearts and diamonds
		}
		return "\033[37m"; // Default color for spades and clubs
	}

	// Function to get the suit name
	static string getSuitName(int suit) {
		if (suit == heart) {
			return "Hearts";
		}
		else if (suit == diamond) {
			return "Diamonds";
		}
		else if (suit == club) {
			return "Clubs";
		}
		else if (suit == spade) {
			return "Spades";
		}
		return ""; // Handle unexpected suit
	}

	// Function to get the rank symbol
	static string getRankSymbol(int rank) {
		if (rank == 1) {
			return "A"; // Ace
		}
		else if (rank == 11) {
			return "J"; // Jack
		}
		else if (rank == 12) {
			return "Q"; // Queen
		}
		else if (rank == 13) {
			return "K"; // King
		}
		return to_string(rank); // Numeric rank
	}
public:

	card(int r = 0, int s = 0, bool b = false) : rank(r), suit(s), show(b) { }



	friend ostream& operator<<(ostream& out, const card& c) {
		if (c.show) {
			outputCard(out, c);
		}
		else {
			out << "[ ]"; // Display placeholder for hidden cards
		}
		return out; // Return the output stream
	}



	void cardshow() //to set the card to be displayed
	{
		show = true;
	}

	void cardHide() //to set the card to be hidden or [ ] 
	{
		show = false;
	}

	int getRank() //return rank of card
	{
		return rank;
	}

	int getSuit() //return suit of card
	{
		return suit;
	}

	~card()
	{

	}
};

//doubly linked list
template<class T> 
class DLL
{
private:

	template<class T> 
	class Node
	{
	public:
		T data;
		Node<T>* next; 
		Node<T>* prev; 

		Node() : next(nullptr), prev(nullptr) {}// default constructor

		// Overloaded constructor
		Node(T x, Node<T>* NextPtr = nullptr, Node<T>* PrevPtr = nullptr) : data(x), next(NextPtr), prev(PrevPtr) {}

		~Node() {}
	};

	//class terator can access nodes outside of list class for card and command movement without deletion or creation of new nodes
	template <class T>
	class ListIterator
	{
	private:
		Node<T>* iptr;
	public:

		ListIterator(Node<T>* curr = 0) :iptr(curr) {	}

		ListIterator& operator++()  //Pre-fix increment
		{
			if (iptr)
			{
				iptr = iptr->next;
			}
			return *this;
		}


		T* operator->() {
			return &(iptr->data);
		}
	


		Node<T>* getiptr() //used to access the node within the iterator
		{
			return iptr;
		}

	};

	Node<T>* head; //dummy head
	Node<T>* tail; //dummy tail
	int size; //size of list

public:

	typedef ListIterator<T> Iterator; //defining iterator to access in the program

	Iterator begin() //to get the head of the list 
	{
		Iterator I(head->next);// dummy head->next
		return I;
	}

	Iterator end() //to get the tail of the list
	{
		Iterator I(tail->prev);//dummy tail->prev
		return I;
	}

	DLL() : head(new Node<T>()), tail(new Node<T>()), size(0) {}

	void printFwd() // Print the list from head to tail to display cards in a column
	{
		cout << "( " << size << " cards ) ";

		Node<T>* temp = head->next;
		while (temp != tail)
		{
			cout << temp->data << " ";
			temp = temp->next;
		}
		cout << endl;
	}

	void InsertToTail(T const element)//append at end
	{
		Node<T>* newNode = new Node<T>(element);

		if (size == 0)
		{
			head->next = newNode;
			newNode->prev = head;
			newNode->next = tail;
			tail->prev = newNode;
		}
		else
		{
			newNode->prev = tail->prev;
			newNode->next = tail;
			tail->prev->next = newNode;
			tail->prev = newNode;
		}
		size++; // Increment the size of the list
	}

	void InsertToHead(T const element) // append an element at the start of the list
	{
		Node<T>* newNode = new Node<T>(element); // Create a new node with the given element

		if (head->next != nullptr)
		{
			newNode->next = head->next;
			newNode->prev = head;
			head->next->prev = newNode;
			head->next = newNode;
		}
		else
		{
			head->next = newNode;
			newNode->prev = head;
			newNode->next = tail;
			tail->prev = newNode;
		}
		size++;
	}

	void RemoveFromTail()// removal from end
	{
		if (size == 0) return;

		Node<T>* temp = tail->prev;
		if (temp == head)
		{
			head->next = tail;
			tail->prev = head;
		}
		else
		{
			tail->prev = temp->prev;
			temp->prev->next = tail;
		}
		delete temp;
		size--;
	}

	void RemoveFromHead()//remove head
	{
		if (size == 0) return;

		Node<T>* temp = head->next;
		head->next = temp->next;
		if (temp->next != tail)
		{
			temp->next->prev = head;
		}
		else
		{
			tail->prev = head;
		}
		delete temp;
		size--;
	}

	void ShowTail()
	{
		Node<T>* temp = tail->prev;
		if (temp != head)
		{
			temp->data.cardshow();
		}
	}

	void Hidetail()
	{
		Node<T>* temp = tail->prev;
		if (temp != head)
		{
			temp->data.cardHide();
		}
	}

	int getRank()
	{
		Node<T>* temp = tail->prev;
		if (temp != head)
		{
			return temp->data.getRank();
		}

	}

	int getSuit()
	{
		Node<T>* temp = tail->prev;
		if (temp != head)
		{
			return temp->data.getSuit();
		}

	}

	int getIndexRank(int inx) // rank of card at that index
	{
		Node<T>* temp = tail->prev;
		int count = 0;

		while (temp != head && count < inx)
		{
			if (count == inx - 1)
			{
				return temp->data.getRank();
			}
			temp = temp->prev;
			count++;
		}

	}

	int getIndexSuit(int inx) //  suit of the card at the particular index
	{
		Node<T>* temp = tail->prev;
		int count = 0;

		while (temp != head && count < inx)
		{
			if (count == inx - 1)
			{
				return temp->data.getSuit();
			}
			temp = temp->prev;
			count++;
		}

	}

	int getSize() // get the size of list
	{
		return size;
	}

	T getHeadData() // get the card stored at the start of the list 
	{
		return head->next->data; //head->next as it is a dummy node
	}


	//stack based function
	void pushVal(Iterator& ptr)//store a card or command at the top of the stack by pushing it
	{
		Node<T>* newNode = ptr.getiptr();
		if (head->next != nullptr)
		{
			Node<T>* temp = head->next;
			head->next = newNode;
			head->next->next = temp;
			temp->prev = head->next;
			head->next->prev = head;
		}
		else
		{
			head->next = newNode;
			head->next->next = nullptr;
			head->next->prev = head;
		}
		size++;
	}

	//stack based function
	Iterator popVal()//remove a card or command at the top of the stack by popping it
	{
		if (!isEmpty())
		{
			Iterator ret = head->next;
			Node<T>* temp = head->next;
			head->next = temp->next;

			if (head->next != nullptr)
			{
				head->next->prev = head;
			}

			size--;
			return ret;
		}
		return Iterator(); // Return a default iterator if the list is empty
	}

	
	// shifts a card from the waste pile to the chosen column by altering the tail
	void MoveWasteToCol(Iterator& W)
	{
		Node<T>* temp = W.getiptr();
		temp->next = tail;
		tail->prev->next = temp;
		temp->prev = tail->prev;
		tail->prev = temp;
		size++;
	}


	Iterator MoveFromEnd()
	{
		if (!isEmpty())
		{
			Iterator ret = tail->prev;
			Node<T>* temp = tail->prev;
			tail->prev = temp->prev;

			if (temp->prev != nullptr)
			{
				temp->prev->next = tail;
			}

			size--;
			return ret;
		}

		return Iterator(); // Return a default iterator if the list is empty
	}



	//function used to remove sublist of cards from the desired column through an iterator
	Iterator MoveSubList(int index)
	{
		if (index < 1 || isEmpty())
		{
			return Iterator(); // Return a default iterator if index is invalid or list is empty
		}

		Node<T>* temp = tail->prev;

		if (index == 1)
		{
			Iterator ret = temp;
			tail->prev = temp->prev;
			if (temp->prev != nullptr)
			{
				temp->prev->next = tail;
			}
			size--;
			return ret;
		}
		else
		{
			for (int i = 0; i < index - 1 && temp != head; i++)
			{
				temp = temp->prev;
			}

			if (temp == head)
			{
				return Iterator(); // Return a default iterator if the index exceeds the list size
			}

			Iterator ret = temp;
			tail->prev = temp->prev;
			if (temp->prev != nullptr)
			{
				temp->prev->next = tail;
			}
			size -= index;
			return ret;
		}
	}

	// shifts a card from the chosen foundation to the chosen column by updating the tail
	void MoveFoundationToCol(Iterator& W)
	{
		Node<T>* temp = W.getiptr();
		temp->next = tail;
		tail->prev->next = temp;
		temp->prev = tail->prev;
		tail->prev = temp;
		size++;
	}

	//this function shifts a sublist of cards from a chosen tableau column to another chosen tableau column
	//by linking the sublist to the end of the end of the column which calls the fuunction
	void MoveColToCol(Iterator& W, int count)
	{
		Node<T>* start = W.getiptr();
		start->prev = tail->prev;

		if (count == 1)
		{
			start->next = tail;
			tail->prev->next = start;
			tail->prev = start;
			size++;
		}
		else
		{
			Node<T>* curr = start;
			tail->prev->next = curr;

			for (int i = 1; i < count && curr->next != nullptr; i++)
			{
				curr = curr->next;
			}

			curr->next = tail;
			tail->prev = curr;
			size += count;
		}
	}


	bool isEmpty() //whether list is empty or not
	{
		return head->next == 0;
	}

	T getData() //retrieve  data stored at the head
	{
		return head->next->data;
	}

	~DLL() //  clear the list of all nodes
	{
		Node<T>* current = head->next;

		while (current != nullptr)
		{
			Node<T>* nextNode = current->next;
			delete current;
			current = nextNode;
		}

		head->next = nullptr;
		tail->prev = nullptr;
	}
};

//Stack class used to implement stock , waste and foundation piles
template <class T>
class Stack
{
private:
	DLL<T> head; //stacks have been made through linked list implementation
public:
	Stack() {}

	void push(T element) //pushing element at top
	{
		head.InsertToHead(element);
	}

	void pop() //removing element from top
	{
		head.RemoveFromHead();
	}

	//function used to print the stock pile
	void DisplayStock()
	{
		cout << "[ ]" << endl; //displaying [ ] as all cards are hidden in stock pile
		cout << "( ";
		if (head.getSize() >= 0)
			cout << head.getSize();
		else cout << 0;
		cout << " cards ) " << endl;
		cout << endl;
	}

	//function used to print the waste pile
	void DispalyWaste()
	{
		if (head.getSize() != 0)
		{
			cout << head.getHeadData() << endl;
		}
		else
		{
			cout << "[ ]" << endl;
		}
		if(head.getSize()==25)
			cout << "( " << 24 << " cards ) " << endl;
		else cout << "( " << head.getSize() << " cards ) " << endl;
		cout << endl;
	}

	//push a card or command in a stack without creating or deleting nodes hence the use of iterators
	void pushitem(DLL<card>::Iterator& ptr)
	{
		head.pushVal(ptr); //function made in tableau class
	}

	//pop a card or command in a stack without creating or deleting nodes hence the use of iterators
	DLL<card>::Iterator popitem()
	{
		return head.popVal(); //function made in tableau class
	}

	//used to print the foundation stacks
	void printFwd()
	{
		if (head.getSize() != 0)
		{
			cout << head.getHeadData() << endl;
		}
		else
		{
			cout << "[  ]" << endl;
		}
		cout << "( " << head.getSize() << " cards ) " << endl;
		cout << endl;
	}

	int getRank() // rank of a card stored in stack
	{
		card d = head.getData();
		return d.getRank();
	}

	int getSuit() // suit of a card stored in stack
	{
		card d = head.getData();
		return d.getSuit();
	}

	bool isEmpty() //checks whether stack is empty or not
	{
		return head.isEmpty();
	}

	T getCommandData()
	{
		return head.getData();
	}

	~Stack() {}
};

// class which holds all stacks and lists
class game
{
private:
	Stack<card> StockPile; //stock pile
	Stack<card> WastePile; //waste pile
	Stack<card> Foundation[4]; //foundation piles statically set to 4 as there are 4 foundation piles
	Stack<Command> Commands; //list of commands to store them for use in undo
	DLL<card> tableau[7]; //Array of columns set statically to 7 as there are 7 Tableau columns
	card* Cards; //deck of cards
	int commandSize; //number of commands
	int TableauShown[7]; //number of visible cards in each column
	int WastePileSize; //number of cards in waste pile
	int StockPileSize; //number of cards in stock pile
	int TableauSize[7]; //total number of cards in each column
	int colSize; //number of columns
	
	int foundationSize; //number of foundation piles
	int FoundationSizes[4]; //number of cards in each foundation
	bool ShowColTop;
	int TableauHidden[7]; //number of hidden cards in each column
	

public:
	game() : foundationSize(4), colSize(7), StockPileSize(0), WastePileSize(0), commandSize(0), ShowColTop(false)
	{
		Cards = new card[52]; // Set deck of cards to 52

		for (int i = 0; i < 7; i++)
		{
			TableauSize[i] = i + 1;
			TableauHidden[i] = 0;
			TableauShown[i] = 0;
		}

		for (int i = 0; i < 4; i++)
		{
			FoundationSizes[i] = 0;
		}
	}

	// function is used to create cards and put them in a deck then shuffling them
	void shuffle()
	{
		int index = 0;

		for (int suit = 1; suit <= 4; suit++) // Loop through suits
		{
			for (int rank = 1; rank <= 13; rank++) // Loop through ranks
			{
				Cards[index++] = card(rank, suit, false); // Create card and assign to deck
			}
		}

		srand(static_cast<unsigned int>(time(0))); // Seed for random number generation

		for (int i = 51; i > 0; i--) // Shuffle the deck
		{
			int rdm = rand() % (i + 1); // Generate a random index
			swap(Cards[i], Cards[rdm]); // Swap cards using function swap
		}
	}

	bool GameWon()// displays won message
	{
		// Check if all foundation sizes are greater than 0
		for (int i = 0; i < 4; i++)
		{
			if (FoundationSizes[i] == 0 || Foundation[i].getRank() != 13)
			{
				return false; // Return false if any foundation is empty or not a King
			}
		}
		return true; // All foundations are full with Kings
	}

	//Display all piles and all columns
	void DisplayGame()
	{
		cout << "Stock ";
		StockPile.DisplayStock();

		cout << "Waste ";
		WastePile.DispalyWaste();

		for (int i = 0; i < foundationSize; i++)
		{
			cout << "Foundation " << i + 1 << " ";
			Foundation[i].printFwd();
		}

		for (int i = 0; i < colSize; i++)
		{
			cout << "Column " << i + 1 << " ";
			tableau[i].printFwd();
		}
	}

	//game is started and we can now play it
	void play()
	{
		int count = 0;

		// Initialize the hidden cards in all 7 columns
		for (int i = 0; i < colSize; i++)
		{
			TableauShown[i] = 0;
			for (int j = 0; j < TableauSize[i]; j++)
			{
				TableauHidden[i]++;
				tableau[i].InsertToTail(Cards[count++]);
			}
		}

		// Flip the last card in each column so it can be seen
		for (int i = 0; i < colSize; i++)
		{
			TableauHidden[i]--;
			TableauShown[i]++;
			tableau[i].ShowTail();
		}

		// Put the remaining cards in the stock pile
		StockPileSize = deckSize - count;
		for (int i = 0, j = count; i < StockPileSize; j++, i++)
		{
			StockPile.push(Cards[j]);
		}

		// Initially display all piles and columns at the start of the game
		DisplayGame();

		int QuitFlag = 0;
		while (!GameWon() && QuitFlag == 0)
		{
			string command;
			cout << endl << "PRESS: s to DRAW, m to MOVE , z to UNDO, q to QUIT" << endl;
			getline(cin, command); // Command sent to the process command function
			cout << endl << endl;

			int result = CommandParse(command);
			if (result == 0)
			{
				if (command == string(1, 'q'))
				{
					QuitFlag = 1;
					lost();
				}
				else cout << "INVALID COMMAND" << endl << endl; // If the command sent is invalid 
			}
			else if (result == 1)
			{
				DisplayGame(); // Display if the command is valid
			}

		}

		cout << "-------------------------------------------------------------------------------------------------------------" << endl;
		cout << endl << endl;

		if (GameWon())
		{
			won();
		}

	}

	//This function is used to move a card from waste pile to a chosen column
	bool MoveWasteToColumn(int destIndex) // Index of column
	{
		int i = destIndex;
		int colSize = TableauSize[i];

		if (WastePileSize == 0 || colSize >= 13)
		{
			return false; // No cards in waste or column is full
		}

		int wasteRank = WastePile.getRank();
		int wasteSuit = WastePile.getSuit();

		if (colSize == 0) // If the column is empty
		{
			if (wasteRank == 13) // Only a King can start a new column
			{
				DLL<card>::Iterator wasteitem = WastePile.popitem();
				tableau[i].MoveWasteToCol(wasteitem);
				TableauSize[i]++;
				TableauShown[i]++;
				WastePileSize--;
				return true;
			}
			return false;
		}

		int columnRank = tableau[i].getRank();
		int columnSuit = tableau[i].getSuit();

		bool isRed = (columnSuit == 1 || columnSuit == 2); // Diamond or Heart
		bool isBlack = (columnSuit == 3 || columnSuit == 4); // Club or Spade

		if ((isRed && (wasteSuit == 3 || wasteSuit == 4)) || (isBlack && (wasteSuit == 1 || wasteSuit == 2)))
		{
			if (columnRank - wasteRank == 1) // Check if the rank difference is 1
			{
				DLL<card>::Iterator wasteCard = WastePile.popitem();
				tableau[i].MoveWasteToCol(wasteCard);
				TableauSize[i]++;
				TableauShown[i]++;
				WastePileSize--;
				return true;
			}
		}

		return false;
	}

	//This function is used to move a card from waste pile to a chosen foundation
	bool MoveWasteToFoundation(int destIndex)
	{
		int i = destIndex;
		int foundationSize = FoundationSizes[i];

		if (WastePileSize == 0 || foundationSize >= 13)
		{
			return false; // No cards in waste or foundation is full
		}

		int wasteRank = WastePile.getRank();
		int wasteSuit = WastePile.getSuit();

		if (foundationSize == 0) // If the foundation is empty
		{
			if (wasteRank == 1) // Only an Ace can start a new foundation
			{
				DLL<card>::Iterator wasteCard = WastePile.popitem();
				Foundation[i].pushitem(wasteCard);
				FoundationSizes[i]++;
				WastePileSize--;
				return true;
			}
			return false;
		}

		int foundationRank = Foundation[i].getRank();
		int foundationSuit = Foundation[i].getSuit();

		if (foundationSuit == wasteSuit && wasteRank - foundationRank == 1) // Check suit and rank difference
		{
			DLL<card>::Iterator wasteCard = WastePile.popitem();
			Foundation[i].pushitem(wasteCard);
			FoundationSizes[i]++;
			WastePileSize--;
			return true;
		}

		return false;
	}

	//This function is used to move a card from a chosen column to a chosen foundation
	bool MoveColumnToFoundation(int srcIndex, int destIndex, bool& FlipCol)
	{
		int Cindex = srcIndex;
		int Findex = destIndex;
		int CinxSize = TableauSize[Cindex];

		if (CinxSize == 0)
		{
			return false; // No cards in the column
		}

		int FinxSize = FoundationSizes[Findex];
		int rankC = tableau[Cindex].getRank();

		if (FinxSize == 0) // If the foundation is empty
		{
			if (rankC == 1) // Only an Ace can start a new foundation
			{
				DLL<card>::Iterator W = tableau[Cindex].MoveFromEnd();
				Foundation[Findex].pushitem(W);
				FoundationSizes[Findex]++;
				TableauSize[Cindex]--;
				TableauShown[Cindex]--;
				if (TableauShown[Cindex] == 0 && TableauHidden[Cindex] > 0)
				{
					tableau[Cindex].ShowTail();
					TableauShown[Cindex]++;
					TableauHidden[Cindex]--;
					FlipCol = true;
				}
				return true;
			}
			return false;
		}

		// Get ranks and suits of both cards to compare
		int suitC = tableau[Cindex].getSuit();
		int rankF = Foundation[Findex].getRank();
		int suitF = Foundation[Findex].getSuit();

		if (suitF == suitC && rankC - rankF == 1) // Check suit and rank difference
		{
			DLL<card>::Iterator W = tableau[Cindex].MoveFromEnd();
			Foundation[Findex].pushitem(W);
			FoundationSizes[Findex]++;
			TableauSize[Cindex]--;
			TableauShown[Cindex]--;
			if (TableauShown[Cindex] == 0 && TableauHidden[Cindex] > 0)
			{
				tableau[Cindex].ShowTail();
				TableauShown[Cindex]++;
				TableauHidden[Cindex]--;
				FlipCol = true;
			}
			return true;
		}

		return false;
	}

	//This function is used to move a card from a chosen foundation to a chosen column
	bool MoveFoundationToColumn(int srcIndex, int destIndex)
	{
		int Findex = srcIndex;
		int Cindex = destIndex;
		int FinxSize = FoundationSizes[Findex];

		if (FinxSize == 0)
		{
			return false; // No cards in the foundation
		}

		int rankF = Foundation[Findex].getRank();

		if (TableauSize[Cindex] == 0) // If the column is empty
		{
			if (rankF == 13) // Only a King can start a new column
			{
				DLL<card>::Iterator W = Foundation[Findex].popitem();
				tableau[Cindex].MoveFoundationToCol(W);
				TableauSize[Cindex]++;
				TableauShown[Cindex]++;
				FoundationSizes[Findex]--;
				return true;
			}
			return false;
		}

		// Get ranks and suits of both cards to compare
		int suitF = Foundation[Findex].getSuit();
		int rankC = tableau[Cindex].getRank();
		int suitC = tableau[Cindex].getSuit();

		bool isRed = (suitC == 1 || suitC == 2); // Diamond or Heart
		bool isBlack = (suitC == 3 || suitC == 4); // Club or Spade

		if ((isRed && (suitF == 3 || suitF == 4)) || (isBlack && (suitF == 1 || suitF == 2)))
		{
			if (rankC - rankF == 1) // Check if the rank difference is 1
			{
				DLL<card>::Iterator W = Foundation[Findex].popitem();
				tableau[Cindex].MoveFoundationToCol(W);
				TableauSize[Cindex]++;
				TableauShown[Cindex]++;
				FoundationSizes[Findex]--;
				return true;
			}
		}

		return false;
	}

	//This function is used to move a sublist of cards from a chosen column to another desired column
	bool MoveColumnToColumn(int srcIndex, int destIndex, int count, bool& FlipCol)
	{
		int i = srcIndex;
		int j = destIndex;
		int Col1Size = TableauSize[i];

		// Check if there are cards in the source column
		if (Col1Size == 0)
		{
			return false;
		}

		if (TableauSize[j] == 0) // If the destination column is empty
		{
			int rank = tableau[i].getIndexRank(count);
			if (rank == 13) // Only a King can start a new column
			{
				DLL<card>::Iterator W = tableau[i].MoveSubList(count);
				tableau[j].MoveColToCol(W, count);
				TableauSize[j] += count;
				TableauShown[j] += count;
				TableauSize[i] -= count;
				TableauShown[i] -= count;
				if (TableauShown[i] == 0 && TableauHidden[i] > 0)
				{
					tableau[i].ShowTail();
					TableauShown[i]++;
					TableauHidden[i]--;
					FlipCol = true;
				}
				return true;
			}
			return false;
		}

		// Get ranks and suits of both cards to compare
		int rankCol1 = tableau[i].getIndexRank(count);
		int suitCol1 = tableau[i].getIndexSuit(count);
		int rankCol2 = tableau[j].getRank();
		int suitCol2 = tableau[j].getSuit();

		bool isRed = (suitCol2 == 1 || suitCol2 == 2); // Diamond or Heart
		bool isBlack = (suitCol2 == 3 || suitCol2 == 4); // Club or Spade

		if ((isRed && (suitCol1 == 3 || suitCol1 == 4)) || (isBlack && (suitCol1 == 1 || suitCol1 == 2)))
		{
			if (rankCol2 - rankCol1 == 1) // Check if the rank difference is 1
			{
				DLL<card>::Iterator W = tableau[i].MoveSubList(count);
				tableau[j].MoveColToCol(W, count);
				TableauSize[j] += count;
				TableauShown[j] += count;
				TableauSize[i] -= count;
				TableauShown[i] -= count;
				if (TableauShown[i] == 0 && TableauHidden[i] > 0)
				{
					tableau[i].ShowTail();
					TableauShown[i]++;
					TableauHidden[i]--;
					FlipCol = true;
				}
				return true;
			}
		}

		return false;
	}

	//Function used to draw a card from stock pile and place it in waste pile
	bool Draw()
	{
		if (!StockPile.isEmpty()) // If stock has cards
		{
			DLL<card>::Iterator d = StockPile.popitem(); // Use iterator for card movement
			d->cardshow(); // Show the card as all cards in the waste pile are displayed
			WastePile.pushitem(d);
			StockPileSize--; // Decrease stock size
			WastePileSize++; // Increase waste size
			return true;
		}
		else if (!WastePile.isEmpty())
		{
			// If stock is empty, move all waste cards back to stock
			while (!WastePile.isEmpty())
			{
				DLL<card>::Iterator d = WastePile.popitem();
				d->cardHide(); // Hide card as all cards in stock are hidden
				StockPile.pushitem(d);
				StockPileSize++;
				WastePileSize--;
			}
			return true;
		}
		else
		{
			return false;
		}
	}

	//Function used to draw a card from waste pile and place it in atock pile
	void UndoDraw()
	{
		if (!WastePile.isEmpty())
		{
			DLL<card>::Iterator d = WastePile.popitem();
			d->cardHide(); // Hide card as all cards in stock are hidden
			StockPile.pushitem(d);
			StockPileSize++;
			WastePileSize--;
		}
		else
		{
			while (!StockPile.isEmpty())
			{
				DLL<card>::Iterator d = StockPile.popitem();
				d->cardshow(); // Hide card as all cards in stock are hidden
				WastePile.pushitem(d);
				StockPileSize--;
				WastePileSize++;
			}
		}
	}

	//This function is used to move a card from foundation pile to waste pile
	void UndoMoveWasteToFoundation(int srcIndex)
	{
		int index = srcIndex;
		DLL<card>::Iterator W = Foundation[index].popitem(); // Pop card from foundation pile
		WastePile.pushitem(W);
		FoundationSizes[index]--; // Decrease number of cards in the foundation pile
		WastePileSize++; // Increase size of waste pile
	}


	//This function is used to move a card from the column back to waste pile by undoing the command
	void UndoMoveWasteToColumn(int destIndex)
	{
		int index = destIndex;
		DLL<card>::Iterator W = tableau[index].MoveFromEnd(); // Get card from end of column
		WastePile.pushitem(W); // Push card back into waste pile
		TableauSize[index]--;
		TableauShown[index]--;
		WastePileSize++;
	}

	//This function is used to move a card from a chosen column to a chosen foundation by through undo
	void UndoMoveFoundationToColumn(int srcIndex, int destIndex)
	{
		int Findex = srcIndex; // Foundation index should be the source
		int Cindex = destIndex; // Column index should be the destination

		DLL<card>::Iterator W = tableau[Cindex].MoveFromEnd(); // Remove card from end of Tableau column
		Foundation[Findex].pushitem(W); // Push card back to foundation
		FoundationSizes[Findex]++; // Increase number of cards in the foundation pile
		TableauSize[Cindex]--; // Reduce size of the column
		TableauShown[Cindex]--; // Reduce the number of displayed cards in the tableau
	}

	void UndoMoveColumnToFoundation(int srcIndex, int destIndex, bool FlipSet)
	{
		int Cindex = srcIndex;
		int Findex = destIndex;

		if (FlipSet)
		{
			tableau[Cindex].Hidetail(); // Hide the tail card
			TableauHidden[Cindex]++;
			TableauShown[Cindex]--;
		}

		DLL<card>::Iterator W = Foundation[Findex].popitem(); // Pop card from foundation
		tableau[Cindex].MoveFoundationToCol(W); // Move card back to column
		TableauSize[Cindex]++;
		TableauShown[Cindex]++;
		FoundationSizes[Findex]--;
	}

	void UndoMoveColumnToColumn(int srcIndex, int destIndex, int count, bool FlipSet)
	{
		int Col1index = srcIndex;
		int Col2index = destIndex;

		if (FlipSet && TableauSize[Col1index] > 0)
		{
			tableau[Col1index].Hidetail(); // Hide the tail card
			TableauHidden[Col1index]++;
			TableauShown[Col1index]--;
		}

		DLL<card>::Iterator W = tableau[Col2index].MoveSubList(count); // Move sublist from source
		tableau[Col1index].MoveColToCol(W, count); // Move sublist to destination

		TableauSize[Col1index] += count; // Increase number of cards in destination column
		TableauShown[Col1index] += count; // Increase number of shown cards in destination column
		TableauSize[Col2index] -= count; // Decrease number of cards in source column
		TableauShown[Col2index] -= count; // Decrease number of shown cards in source column
	}

	//Function used to process all Undo Commands
	void UndoCommand(Command& P)
	{
		// If the command is a movement
		if (P.getwork() == 'm' || P.getwork() == 'M')
		{
			char src = P.getSrc();
			char dest = P.getDest();

			if (src == 'w' || src == 'W') // Movement from waste
			{
				if (dest == 'c' || dest == 'C') // Waste to column
				{
					UndoMoveWasteToColumn(P.getDestIndex());
				}
				else if (dest == 'f' || dest == 'F') // Waste to foundation
				{
					UndoMoveWasteToFoundation(P.getDestIndex());
				}
			}
			else if (src == 'c' || src == 'C') // Movement from column
			{
				if (dest == 'f' || dest == 'F') // Column to foundation
				{
					UndoMoveColumnToFoundation(P.getSrcIndex(), P.getDestIndex(), P.getColTopShow());
				}
				else if (dest == 'c' || dest == 'C') // Column to column
				{
					UndoMoveColumnToColumn(P.getSrcIndex(), P.getDestIndex(), P.getCount(), P.getColTopShow());
				}
			}
			else if (src == 'f' || src == 'F') // Movement from foundation
			{
				if (dest == 'c' || dest == 'C') // Foundation to column
				{
					UndoMoveFoundationToColumn(P.getSrcIndex(), P.getDestIndex());
				}
			}
		}
		// If the command is to draw a card
		else if (P.getwork() == 's' || P.getwork() == 'S')
		{
			UndoDraw();
		}
	}

	//Function used to process command sent from play function
	bool CommandParse(string com)
	{
		Command P(com);
		bool Valid = P.CommandCheck(); // Parse command and check whether it is valid

		if (!Valid) return false;

		char action = P.getwork();
		char src = P.getSrc();
		char dest = P.getDest();

		if (action == 'm' || action == 'M') // Movement command
		{
			if (src == 'w' || src == 'W') // From waste
			{
				if (dest == 'c' || dest == 'C') // Waste to column
				{
					if (MoveWasteToColumn(P.getDestIndex()))
					{
						Commands.push(P);
						commandSize++;
						return true;
					}
				}
				else if (dest == 'f' || dest == 'F') // Waste to foundation
				{
					if (MoveWasteToFoundation(P.getDestIndex()))
					{
						Commands.push(P);
						commandSize++;
						return true;
					}
				}
			}
			else if (src == 'c' || src == 'C') // From column
			{
				if (dest == 'f' || dest == 'F') // Column to foundation
				{
					if (MoveColumnToFoundation(P.getSrcIndex(), P.getDestIndex(), ShowColTop))
					{
						if (ShowColTop) P.setColTopShow();
						ShowColTop = false;
						Commands.push(P);
						commandSize++;
						return true;
					}
				}
				else if (dest == 'c' || dest == 'C') // Column to column
				{
					if (MoveColumnToColumn(P.getSrcIndex(), P.getDestIndex(), P.getCount(), ShowColTop))
					{
						if (ShowColTop) P.setColTopShow();
						ShowColTop = false;
						Commands.push(P);
						commandSize++;
						return true;
					}
				}
			}
			else if (src == 'f' || src == 'F') // From foundation
			{
				if (dest == 'c' || dest == 'C') // Foundation to column
				{
					if (MoveFoundationToColumn(P.getSrcIndex(), P.getDestIndex()))
					{
						Commands.push(P);
						commandSize++;
						return true;
					}
				}
			}
		}
		else if (action == 's' || action == 'S') // Draw command
		{
			if (Draw())
			{
				Commands.push(P);
				commandSize++;
				return true;
			}
		}
		else if (action == 'z' || action == 'Z') // Undo command
		{
			if (commandSize!=0)
			{
				Command lastCommand = Commands.getCommandData();
				UndoCommand(lastCommand);
				Commands.pop();
				commandSize--;
				return true;
			}
			else return false;
		}

		return false; // Default return for invalid or unhandled commands
	}
	void pause(int milliseconds) {
		std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
	}
	void lost() {
		string color = "\033[1;31m"; // Bold red for loss
		string reset = "\033[0m";    // Reset color

		cout << color << "\n";
		cout << "  [][][][][][][]      [][][][][][]     [][][]    [][][]       [][][][][][][][]" << reset << endl;
		cout << "  []          []      []        []     []  []    []  []       []              " << reset << endl;
		cout << "  []          []      []        []     []  []    []  []       []              " << reset << endl;
		cout << "  []          []      []        []     []  []    []  []       []              " << reset << endl;
		cout << "  []                  []        []     []  [][][][]  []       [][][][][][][][]" << reset << endl;
		cout << "  []                  [][][][][][]     []            []       []              " << reset << endl;
		cout << "  []    [][][][]      []        []     []            []       []              " << reset << endl;
		cout << "  []          []      []        []     []            []       []              " << reset << endl;
		cout << "  []          []      []        []     []            []       []              " << reset << endl;
		cout << "  [][][][][][][]      []        []     []            []       [][][][][][][][]" << reset << endl;

		pause(1000); // Pause for effect
		cout << color << "\n";
		cout << "  [][][][][][][]  []                  []  [][][][][][][][][]  [][][][][][][][]" << reset << endl;
		cout << "  []          []   []                []   []                  []            []" << reset << endl;
		cout << "  []          []    []              []    []                  []            []" << reset << endl;
		cout << "  []          []     []            []     []                  []            []" << reset << endl;
		cout << "  []          []      []          []      [][][][][][][][][]  [][][][][][][][]" << reset << endl;
		cout << "  []          []       []        []       []                  []  [][]        " << reset << endl;
		cout << "  []          []        []      []        []                  []    [][]      " << reset << endl;
		cout << "  []          []         []    []         []                  []      [][]    " << reset << endl;
		cout << "  []          []          []  []          []                  []        [][]  " << reset << endl;
		cout << "  [][][][][][][]            []            [][][][][][][][][]  []          [][]" << reset << endl;

		pause(1000); // Pause for effect
	}
	void won() {
		string color = "\033[1;34m"; // Bold blue for win
		string reset = "\033[0m";    // Reset color

		cout << color << "\n";
		cout << "  []          []      [][][][][][]     []          []       []            []     []     []                  []" << reset << endl;
		cout << "  []          []      []        []     []          []       []            []     []     [][]                []" << reset << endl;
		cout << "  []          []      []        []     []          []       []            []     []     []  []              []" << reset << endl;
		cout << "  []          []      []        []     []          []       []            []     []     []    []            []" << reset << endl;
		cout << "  [][][][][][][]      []        []     []          []       []            []     []     []      []          []" << reset << endl;
		cout << "        []            []        []     []          []       []            []     []     []        []        []" << reset << endl;
		cout << "        []            []        []     []          []       []  [][][][]  []     []     []          []      []" << reset << endl;
		cout << "        []            []        []     []          []       []  []    []  []     []     []            []    []" << reset << endl;
		cout << "        []            []        []     []          []       []  []    []  []     []     []              []  []" << reset << endl;
		cout << "        []            [][][][][][]     [][][][][][][]       [][][]    [][][]     []     []                [][]" << reset << endl;

		pause(1000); // Pause for effect
	}

	~game()
	{
		delete[] Cards;
	}

};


int main()
{


	game SolitaireGame; 
	SolitaireGame.shuffle(); //shuffle cards
	SolitaireGame.play(); 


	system("pause");
	return 0;
}