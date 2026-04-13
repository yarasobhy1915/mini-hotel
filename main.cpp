# include <iostream>
# include <fstream>
# include <string>
using namespace std;

struct Date {
	int day;
	int month;
	int year;
};

struct customer {
	string name;
	int customerId;
	string email;
	string username;
	string password;
	long long creditCardNumber;
	int roomNumber;
	Date startDate;
	Date endDate;
};

struct room {
	int roomNumber;
	int customerNumber;
	bool bookingStatus;
	string type;
};

void cancelReservation(string searchName, customer customers[], int customerCount, room rooms[5][10]) {
	bool isFound = false;

	for (int i = 0; i < customerCount; i++) {
		if (customers[i].name == searchName) {
			int targetRoom = customers[i].roomNumber;
			for (int floor = 0; floor < 5; floor++) {
				for (int r = 0; r < 10; r++) {
					if (rooms[floor][r].roomNumber == targetRoom) {
						rooms[floor][r].bookingStatus = false;
						rooms[floor][r].customerNumber = 0;
						isFound = true;
						break;
					}
				}
				if (isFound) break;
			}
			customers[i].roomNumber = 0;
			if (isFound) break;
		}
	}

	if (isFound) {
		cout << "Your reservation is cancelled successfully" << endl;
	}
	else {
		cout << "Sorry this name is not found!" << endl;
	}
}

struct admin {
	int adminID;
	string username;
	string password;
};

struct review {
	int reviewID;
	int reviewNumber;
	string reviewContent;
	Date dateOfReview; // for the 30 day requierment 
};

room rooms[5][10];
customer customers[100];
review reviews[10];
admin admins[5];

int main() {
	// initialization for rooms
	for (int i = 0; i < 5; i++) { //5 floors
		for (int j = 0; j < 10; j++) { //10 rooms per floor
			rooms[i][j].roomNumber = (i + 1) * 100 + (j + 1);// عشان أرقم الأوض من 100 لحد 150
			if (j % 2 == 0) {
				rooms[i][j].bookingStatus = true;
			}
			else {
				rooms[i][j].bookingStatus = false; // في الاول كله فاضي
			}
			rooms[i][j].customerNumber = -1; // محدش غير حاجة لسه
		}
	}

	room tempRoom;
	cout << "Enter the type of the room: ";
	cin >> tempRoom.type;

	if (tempRoom.type == "suite") {
		cout << "the price is 1200" << endl;
	}
	else if (tempRoom.type == "double") {
		cout << "the price is 900.5" << endl;
	}
	else if (tempRoom.type == "single") {
		cout << "the price is 700.0" << endl;
	}
	else {
		cout << "invalid type " << endl;
	}

	string nameToCancel;
	cout << "Enter customer Name to cancel his reservation: ";
	cin.ignore();
	getline(cin, nameToCancel);

	cancelReservation(nameToCancel, customers, 100, rooms);

	return 0;
}