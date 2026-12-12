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
    while (recv_line(client, text, pending)) {
        std::cout << "Client: " << text << '\n';
        if (text == "#exit") break;
        if (!send_line(client, text)) break;
    }
    closesocket(client);
    closesocket(listening);
    WSACleanup();
    std::cout << "TCP server stopped\n";
    return 0;
}
