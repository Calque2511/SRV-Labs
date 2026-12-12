#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "tcp_message.h"

int main() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
    SOCKET listening = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listening == INVALID_SOCKET) {
        std::cerr << "socket error: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(54001);
    address.sin_addr.s_addr = INADDR_ANY;
    if (bind(listening, reinterpret_cast<sockaddr*>(&address), sizeof(address)) == SOCKET_ERROR) {
        std::cerr << "bind error: " << WSAGetLastError() << '\n';
        closesocket(listening);
        WSACleanup();
        return 1;
    }
    if (listen(listening, SOMAXCONN) == SOCKET_ERROR) {
        std::cerr << "listen error: " << WSAGetLastError() << '\n';
        closesocket(listening);
        WSACleanup();
        return 1;
    }
    std::cout << "TCP server started on port 54001\n";
    SOCKET client = accept(listening, nullptr, nullptr);
    if (client == INVALID_SOCKET) {
        std::cerr << "accept error: " << WSAGetLastError() << '\n';
        closesocket(listening);
        WSACleanup();
        return 1;
    }
    std::cout << "Client connected\n";
    std::string pending;
    std::string text;
    int result = 0;
    while (true) {
        const ReceiveResult received = receive_message(client, text, pending);
        if (received == ReceiveResult::closed) break;
        if (received == ReceiveResult::error) {
            result = 1;
            break;
        }
        std::cout << "Client: " << text << '\n';
        if (text == "#exit") break;
        if (!send_message(client, text)) {
            result = 1;
            break;
        }
    }
    closesocket(client);
    closesocket(listening);
    WSACleanup();
    std::cout << "TCP server stopped\n";
    return result;
}
