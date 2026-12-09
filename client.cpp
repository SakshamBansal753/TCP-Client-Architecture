
#include <winsock2.h>
#include <iostream>
#include <string>

using namespace std;

bool sendAll(SOCKET sock, const string& message) {
    int total = 0;

    while (total < (int)message.size()) {
        int sent = send(
            sock,
            message.c_str() + total,
            (int)message.size() - total,
            0
        );

        if (sent <= 0)
            return false;

        total += sent;
    }

    return true;
}

bool receiveLine(SOCKET sock, string& message) {
    message.clear();
    char ch;

    while (true) {
        int received = recv(sock, &ch, 1, 0);

        if (received <= 0)
            return false;

        if (ch == '\n')
            break;

        message += ch;
    }

    return true;
}

int main() {

    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
        return 1;

    SOCKET client_socket = socket(
        AF_INET,
        SOCK_STREAM,
        IPPROTO_TCP
    );

    if (client_socket == INVALID_SOCKET) {
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (connect(
        client_socket,
        (sockaddr*)&server_addr,
        sizeof(server_addr)
    ) == SOCKET_ERROR) {

        cout << "Connection failed: " << WSAGetLastError() << endl;

        closesocket(client_socket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

    string message;

    while (true) {

        cout << "\nClient: ";
        if (!getline(cin, message))
            break;

        if (!sendAll(client_socket, message + "\n")) {
            cout << "Sending failed." << endl;
            break;
        }

        if (message == "exit")
            break;

        string response;

        if (!receiveLine(client_socket, response)) {
            cout << "Server disconnected." << endl;
            break;
        }

        cout << "Server: " << response << endl;

        if (response == "exit")
            break;
    }

    closesocket(client_socket);
    WSACleanup();

    return 0;
}
