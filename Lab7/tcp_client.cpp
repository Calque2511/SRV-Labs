#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "tcp_message.h"

int main() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket error: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(54001);
    if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) != 1) {
        std::cerr << "Invalid server address\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    if (connect(sock, reinterpret_cast<sockaddr*>(&server), sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "connect error\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    std::cout << "TCP client connected. #exit to stop\n";
    std::string message;
    std::string pending;
    int result = 0;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, message)) message = "#exit";
        if (message.empty()) continue;
        if (message.size() > max_message_size) {
            std::cerr << "Message is too long, maximum is 2048 bytes\n";
            continue;
        }
        if (!send_message(sock, message)) {
            result = 1;
            break;
        }
        if (message == "#exit") break;
        std::string answer;
        if (receive_message(sock, answer, pending) != ReceiveResult::message) {
            std::cerr << "Connection ended before the echo\n";
            result = 1;
            break;
        }
        std::cout << "Echo: " << answer << '\n';
    }
    closesocket(sock);
    WSACleanup();
    return result;
}
