#include "TicketList.h"
#include "Helper.h"

// Tao ve
void createTicket(
    UserList& users,
    TripList& trips,
    TicketList& tickets
) {
    string phone, name;

    cout << "\n========== TAO VE ==========\n";

    // Buoc 1: Nhap so dien thoai
    cout << "Nhap so dien thoai: ";
    getline(cin, phone);

    // Buoc 2: Tim User theo so dien thoai
    int index = findUserByPhone(users, phone);

    string userId;

    if (index != -1) {
        userId = users.data[index].userId;

        cout << "\nKhach hang da ton tai!\n";
        cout << "UserId: " << userId << endl;
        cout << "Ten: " << users.data[index].name << endl;
    }
    else {
        cout << "\nKhach hang chua ton tai!\n";

        cout << "Nhap ten khach hang: ";
        getline(cin, name);

        User newUser("", name, phone);

        if (!addUser(users, newUser)) {
            cout << "Khong the tao khach hang!\n";
            return;
        }

        // Tim lai User vua tao de lay UserId
        index = findUserByPhone(users, phone);

        userId = users.data[index].userId;

        cout << "Tao User thanh cong!\n";
        cout << "UserId: " << userId << endl;
    }

    // Buoc 3: Kiem tra danh sach chuyen
    if (trips.data.empty()) {
        cout << "Hien tai khong co chuyen xe!\n";
        return;
    }

    // Hien thi cac chuyen co san
    printTrips(trips);

    int choice;

    cout << "\nChon chuyen: ";
    cin >> choice;
    cin.ignore();

    if (choice < 1 || choice > trips.data.size()) {
        cout << "Lua chon khong hop le!\n";
        return;
    }

    // Lay TripId
    string tripId = trips.data[choice - 1].tripId;

    // Buoc 4: Tao TicketId
    string ticketId;

    do {
        ticketId = Helper::UniqueId("V");
    } while (false);

    // Buoc 5: Luu ve
    Ticket newTicket(ticketId, userId, tripId);

    tickets.data.push_back(newTicket);

    cout << "\nDat ve thanh cong!\n";

    cout << "TicketId: " << ticketId << endl;
    cout << "UserId: " << userId << endl;
    cout << "TripId: " << tripId << endl;
}

// Hien thi danh sach ve
void printTickets(const TicketList& list) {
    if (list.data.empty()) {
        cout << "Chua co ve nao!\n";
        return;
    }

    cout << "\n========== DANH SACH VE ==========\n";

    for (int i = 0; i < list.data.size(); i++) {
        cout << i + 1 << ". "
             << list.data[i].ticketId << " - "
             << list.data[i].userId << " - "
             << list.data[i].tripId << endl;
    }
}