#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "ws2_32.lib")

bool send_line(SOCKET sock, const std::string& text) {
    std::string data = text + '\n';
    std::size_t sent = 0;
    while (sent < data.size()) {
        int part = send(sock, data.data() + sent, static_cast<int>(data.size() - sent), 0);
        if (part <= 0) return false;
        sent += part;
    }
    return true;
}

bool recv_line(SOCKET sock, std::string& text, std::string& pending) {
    while (true) {
        std::size_t end = pending.find('\n');
        if (end != std::string::npos) {
            text = pending.substr(0, end);
            pending.erase(0, end + 1);
            return true;
        }
        char buffer[1024];
        int bytes = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes <= 0) return false;
        pending.append(buffer, bytes);
    }
}

int main() {
    WSADATA data;
    if (WSAStartup(MAKEWORD(2, 2), &data) != 0) return 1;
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(54001);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    if (connect(sock, reinterpret_cast<sockaddr*>(&server), sizeof(server)) == SOCKET_ERROR) {
        std::cerr << "connect error\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }
    std::cout << "TCP client connected. #exit to stop\n";
    std::string message;
    std::string pending;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, message)) message = "#exit";
        if (message.empty()) continue;
        if (!send_line(sock, message)) break;
        if (message == "#exit") break;
        std::string answer;
        if (!recv_line(sock, answer, pending)) break;
        std::cout << "Echo: " << answer << '\n';
    }
    closesocket(sock);
    WSACleanup();
    return 0;
}
