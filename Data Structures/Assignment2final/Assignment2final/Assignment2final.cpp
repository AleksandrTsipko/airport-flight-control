

#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
using namespace std;

enum FlightType { Departure, Arrival };

struct TimeRec { //structure for time
	int hour;
	int min;
};

struct FlightRec { //structure which holds all data fields for each flight
	string FlightNO;
	string Destination;
	TimeRec Time;
	FlightType Ftype;
	bool Delay;
	TimeRec ExpectedTime;
};

bool operator<(const FlightRec& left, const FlightRec& right) { //overloading < sign helps with sorting by compairing flights' times
	if (left.Time.hour < right.Time.hour) {
		return true;
	}
	else if (left.Time.hour == right.Time.hour) {
		return left.Time.min < right.Time.min;
	}
	return false;
}

bool operator==(const FlightRec& left, const FlightRec& right) { //overloading == sing helps with compairing flight numbers for function deleteFlight
	return (left.FlightNO == right.FlightNO);
}

////////

enum errorCode { success, overflow, underflow, notFound };

template <class T>
struct Node { //Node structure
	T entry; //content of node
	Node<T>* next; //pointer to the next node of the list
	Node();
	Node(T item, Node<T>* = nullptr);
};

template <class T>
class List { 
public:
	List(); //default constructor
	void clear(); //clears the list
	bool empty(); //checks if it is empty
	int size() const; //returns the size of the list
	errorCode remove(const T&); //removes node from the list and sorts
	errorCode insert(const T&); //inserts node from the list and sorts
	void returnElement(T&); //fills in missing characteristics for flight information
	errorCode getElement(int index, T&); //returns flights characteristics depending on the index
	~List(); //safeguards
	List(const List<T>&); //safeguards
	void operator = (const List<T>&); //safeguards
protected:
	Node<T>* head; //pointer to the first node
};

template <class T>
Node<T>::Node() {
	next = nullptr;
}

template <class T>
Node<T>::Node(T item, Node<T>* n) {
	entry = item;
	next = n;
}

template <class T>
List<T>::List() {
	head = nullptr;
}

template <class T>
void List<T>::clear() {
	Node<T>* temp;
	while (head != nullptr) {
		temp = head;
		head = head->next;
		delete temp;
	}
}
template <class T>
bool List<T>::empty() {
	return head == nullptr;
}

template <class T>
int List<T>::size() const {
	int count = 0;
	Node<T>* temp = head;
	while (temp != nullptr) {
		count++;
		temp = temp->next;
	}
	return count;
}

template <class T>
errorCode List<T>::remove(const T& item) {
	Node<T>* current = head;
	if (empty()) return underflow;
	if (item < head->entry) return notFound;
	if (item == head->entry) {
		head = head->next;
		delete current;
		return success;
	}
	Node<T>* previous = current;
	current = current->next;
	while (current != nullptr) {
		if (item < head->entry) break;
		if (item == current->entry) {
			previous->next = current->next;
			delete current;
			return success;
		}
		else {
			previous = current;
			current = current->next;
		}
	}

}

template <class T>
errorCode List<T>::insert(const T& item) {
	Node<T>* temp = new(nothrow) Node<T>(item);
	if (temp == nullptr) return overflow;
	else if (empty()) head = temp;
	else if (item < head->entry) {
		temp->next = head;
		head = temp;
	}
	else {
		Node<T>* previous = head, * current = head->next;
		while (current != nullptr) {
			if (item < current->entry) {
				temp->next = current;
				break;
			}
			previous = current;
			current = current->next;
		}
		previous->next = temp;
	}
	return success;
}

template <class T>
List<T>::~List()
{
	Node<T>* tmp;




	while (head != nullptr)
	{
		tmp = head;
		head = head->next;
		delete tmp;
	}
}

template <class T>
List<T>::List(const List<T>& original)
{
	Node<T>* newCopy, * originalNode = original.head;
	if (originalNode == nullptr) head = nullptr;
	else
	{
		head = newCopy = new Node<T>(originalNode->entry);
		while (originalNode->next != nullptr)
		{
			originalNode = originalNode->next;
			newCopy->next = new Node<T>(originalNode->entry);
			newCopy = newCopy->next;
		}
	}
}

template <class T>
void List<T>::operator=(const List<T>& original)
{
	Node<T>* newHead, * newCopy, * originalNode = original.head;
	if (originalNode == nullptr) head = nullptr;
	else
	{
		newCopy = newHead = new Node<T>(originalNode->entry);
		while (originalNode->next != nullptr)
		{
			originalNode = originalNode->next;
			newCopy->next = new Node<T>(originalNode->entry);
			newCopy = newCopy->next;
		}
	}
	clear();
	head = newHead;
}

template <class T>
void List<T>::returnElement(T& item) {
	Node<T>* current;
	current = head;
	while (current != nullptr) {
		if (item == current->entry) {
			item = current->entry;
			break;
		}
		current = current->next;
	}

}

template <class T>
errorCode List<T>::getElement(int index, T& flight) {
	if (index < 0 or index >= size()) {
		return notFound;
	}
	Node<T>* current;
	current = head;
	for (int i = 1; i <= index; i++) {
		current = current->next;
	}
	flight = current->entry;
	return success;
}

////////////////

class Editor { //class which holds all user operations 
private:
	List<FlightRec> flights;
public:
	void addFlight(); //adds new flight to the list
	void deleteFlight(); //removes flight from the list
	void editTime(); //edits time of the flight
	void addDelay(); //adds delay to the flight
	void adaptTime(int& h, int& m); //adjusts time if needed
	void readFromFile(); //reads flight info from the file
	void displayAll(); //displays all flights data
	void displayDepFlights(int hour, int min); //displays all departing flights
	void displayArrFlights(int hour, int min); //displays all arriving flights
	void loadToFile(int hour, int min); //loads flights list to the file when exiting the program
};

void Editor::addFlight() {
	FlightRec flight;
	char choice;
	cout << "\nEnter d for departing flight"
		<< "\nEnter a for arriving flight"
		<< "\nChoice: ";
	cin >> choice;
	cout << "\nEnter flight number: ";
	cin >> flight.FlightNO;
	cout << "\nEnter destination: ";
	cin >> flight.Destination;
	cout << "\nEnter time: "
		<< "\nHours: ";
	cin >> flight.Time.hour;
	cout << "\nMinutes: ";
	cin >> flight.Time.min;
	flight.Delay = false;
	switch (choice) {
	case 'd':
		flight.Ftype = Departure;
		flights.insert(flight);
		break;
	case 'a':
		flight.Ftype = Arrival;
		flights.insert(flight);
		break;
	}
}

void Editor::deleteFlight() {
	string fn;
	cout << "\nEnter flight number to delete: ";
	cin >> fn;
	FlightRec flight;
	flight.FlightNO = fn;
	flight.Time.hour = 23; //setting flight time to the max because > sign 
	flight.Time.min = 59; //is overladed for compairing time and currently there is no data for flights time
	flights.remove(flight);

}

void Editor::editTime() {
	int hour, min;
	string fn;
	cout << "Enter a flight number to edit: ";
	cin >> fn;
	cout << "\nEnter new hours: ";
	cin >> hour;
	cout << "\nEnter new minutes: ";
	cin >> min;
	FlightRec flight;
	flight.FlightNO = fn;
	flights.returnElement(flight);
	flights.remove(flight);
	flight.Time.hour = hour;
	flight.Time.min = min;
	if (flight.Delay) {
		flight.Delay = false;
	}
	flights.insert(flight);
}

void Editor::adaptTime(int& h, int& m) {
	if (m >= 60) {
		h += m / 60;
		m %= 60;
	}
	if (h >= 24) {
		h %= 24;
	}
}


void Editor::addDelay() {
	int hour, min;
	string fn;
	cout << "\nEnter flight number to add delay to: ";
	cin >> fn;
	FlightRec flight;
	flight.FlightNO = fn;
	cout << "Enter hours: ";
	cin >> hour;
	cout << "Enter minutes: ";
	cin >> min;
	flights.returnElement(flight);
	flights.remove(flight);
	flight.ExpectedTime.hour = flight.Time.hour + hour;
	flight.ExpectedTime.min = flight.Time.min + min;
	adaptTime(flight.ExpectedTime.hour, flight.ExpectedTime.min);
	flight.Delay = true;
	flights.insert(flight);
}

void Editor::readFromFile() {
	fstream myFile("flights.txt", ios::in);
	if (!myFile.is_open()) {
		cout << "Error opening file!" << endl;
		return;
	}

	while (!myFile.eof()) {
		FlightRec flight;
		string flightType;

		myFile >> flight.FlightNO;
		myFile >> flight.Destination;
		myFile >> flight.Time.hour;
		myFile >> flight.Time.min;
		myFile >> flight.Delay;
		myFile >> flight.ExpectedTime.hour;
		myFile >> flight.ExpectedTime.min;
		myFile >> flightType;

		if (flightType == "Arrival") {
			flight.Ftype = Arrival;
		}
		else if (flightType == "Departure") {
			flight.Ftype = Departure;
		}
		else {
			cout << "Invalid flight type in file!" << endl;
			continue; 
		}

		flights.insert(flight);
	}
	myFile.close();
	

}

void Editor::displayAll() {
	for (int i = 0; i < flights.size(); i++) {
		FlightRec flight;
		if (flights.getElement(i, flight) != success) {
			cout << "\nError in getElement\n";
		}

		cout << endl << flight.FlightNO << " " << flight.Destination
			<< " " << flight.Time.hour << ":" << flight.Time.min << " ";
		if (flight.Delay) {
			cout << "DELAYED" << " " << flight.ExpectedTime.hour << ":" << flight.ExpectedTime.min;
		}
	}
}

void Editor::displayDepFlights(int hour, int min) {
	for (int i = 0; i < flights.size(); i++) {
		FlightRec flight;
		flights.getElement(i, flight);
		if (flight.Ftype == Departure) {
			if (flight.Delay) {
				if (flight.ExpectedTime.hour >= hour and flight.ExpectedTime.min > min) {
					cout << endl << flight.FlightNO << " "
						<< flight.Destination << " "
						<< flight.Time.hour << ":"
						<< flight.Time.min << " "
						<< "DELAYED" << " "
						<< flight.ExpectedTime.hour << ":"
						<< flight.ExpectedTime.min;

				}
			}
			else {
				if (flight.Time.hour >= hour and flight.Time.min > min) {
					cout << endl << flight.FlightNO << " "
						<< flight.Destination << " "
						<< flight.Time.hour << ":"
						<< flight.Time.min;

				}
			}
		}
	}
}

void Editor::displayArrFlights(int hour, int min) {
	for (int i = 0; i < flights.size(); i++) {
		FlightRec flight;
		flights.getElement(i, flight);
		if (flight.Ftype == Arrival) {
			if (flight.Delay) {
				if (flight.ExpectedTime.hour >= hour and flight.ExpectedTime.min > min) {
					cout << endl << flight.FlightNO << " "
						<< flight.Destination << " "
						<< flight.Time.hour << ":"
						<< flight.Time.min << " "
						<< "DELAYED" << " "
						<< flight.ExpectedTime.hour << ":"
						<< flight.ExpectedTime.min;

				}
			}
			else {
				if (flight.Time.hour >= hour and flight.Time.min > min) {

					cout << endl << flight.FlightNO << " "
						<< flight.Destination << " "
						<< flight.Time.hour << ":"
						<< flight.Time.min;

				}
			}
		}
	}
}

void Editor::loadToFile(int hour, int min) {
	fstream myFile("AFC.txt", ios::out);
	if (!myFile.is_open()) {
		std::cerr << "Error: Could not open the file for writing." << endl;
		return;
	}
	myFile << "Current time: " << hour << ":" << min
		<< "\n                        DEPARTURES                        "
		<< "\n  FLIGHT NO     DESTINATION     TIME     DELAYED     EXPECTED-TIME";
	for (int i = 0; i < flights.size(); i++) {
		FlightRec flight;
		flights.getElement(i, flight);
		if (flight.Ftype == Departure) {
			myFile << "\n    " << flight.FlightNO << "         " << flight.Destination << "        "
				<< flight.Time.hour << ":" << flight.Time.min;
			if (flight.Delay) {
				myFile << "       DELAYED";
				if (flight.ExpectedTime.hour >= hour and flight.ExpectedTime.min > min) {
					myFile << "       " << flight.ExpectedTime.hour << ":" << flight.ExpectedTime.min;
				}
				else {
					myFile << "      ARRIVED";
				}
			}
		}
	}
	myFile << "\nCurrent time: " << hour << ":" << min
		<< "\n                         ARRIVALS                         "
		<< "\n  FLIGHT NO     DESTINATION     TIME     DELAYED     EXPECTED-TIME";
	for (int i = 0; i < flights.size(); i++) {
		FlightRec flight;
		flights.getElement(i, flight);
		if (flight.Ftype == Arrival) {
			myFile << "\n    " << flight.FlightNO << "         " << flight.Destination << "        "
				<< flight.Time.hour << ":" << flight.Time.min;
			if (flight.Delay) {
				myFile << "       DELAYED";
				if (flight.ExpectedTime.hour >= hour and flight.ExpectedTime.min > min) {
					myFile << "       " << flight.ExpectedTime.hour << ":" << flight.ExpectedTime.min;
				}
				else {
					myFile << "      ARRIVED";
				}
			}
		}
	}
	myFile.close();

	

}





//////////////////////////



int main() //client function which allows user to operate flights list
{
	Editor flights;
	flights.readFromFile();
	int hour, min;
	bool exit = false;
	cout << "Welcome to Airport Flight Control"
		<< "\nPlease, enter current time"
		<< "\nHours :";
	cin >> hour;
	cout << "\Minustes: ";
	cin >> min;
	do {
		int choice;
		cout << "\n1)Enter a new flight"
			<< "\n2)Cancel a flight"
			<< "\n3)Modify time of a flight"
			<< "\n4)Add delay to a flight"
			<< "\n5)Display all flights"
			<< "\n6)Display departure flights"
			<< "\n7)Display arrival flights"
			<< "\n8)Exit";
		cout << "\nChoise: ";
		cin >> choice;
		switch (choice) {
		case 1:
			flights.addFlight();
			break;
		case 2:
			flights.deleteFlight();
			break;
		case 3:
			flights.editTime();
			break;
		case 4:
			flights.addDelay();
			break;
		case 5:
			flights.displayAll();
			break;
		case 6:
			flights.displayDepFlights(hour, min);
			break;
		case 7:
			flights.displayArrFlights(hour, min);
			break;
		case 8:
			flights.loadToFile(hour, min);
			exit = true;
			cout << "\nFile name is AFC.txt";
			break;
		}
	} while (exit != true);
	return 0;



}