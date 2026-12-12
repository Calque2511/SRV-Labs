#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

int main() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
    SOCKET sock = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (sock == INVALID_SOCKET) {
        std::cerr << "socket error: " << WSAGetLastError() << '\n';
        WSACleanup();
        return 1;
    }
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(54000);
    if (inet_pton(AF_INET, "127.0.0.1", &server.sin_addr) != 1) {
        std::cerr << "Invalid server address\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    std::string message;
    const std::size_t max_message = 1024;
    std::cout << "UDP client. #exit to stop\n";
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, message)) message = "#exit";
        if (message.size() > max_message) {
            std::cerr << "Message is too long, maximum is 1024 bytes\n";
            continue;
        }
        int sent = sendto(sock, message.c_str(), static_cast<int>(message.size()), 0,
                          reinterpret_cast<sockaddr*>(&server), sizeof(server));
        if (sent == SOCKET_ERROR) {
            std::cerr << "sendto failed, WSA error: " << WSAGetLastError() << '\n';
            closesocket(sock);
            WSACleanup();
            return 1;
        }
        if (message == "#exit") break;
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}
